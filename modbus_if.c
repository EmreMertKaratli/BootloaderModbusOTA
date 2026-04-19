/*
 * modbus_if.c
 *
 *  Created on: Apr 19, 2026
 *      Author: CANAR
 */


#include "modbus_if.h"
#include "flash_if.h"
#include "bootloader.h"
#include "stm32f1xx_hal.h"

#define RX_BUFFER_SIZE 256

extern UART_HandleTypeDef huart1;

static uint8_t rxBuffer[RX_BUFFER_SIZE];
static uint32_t currentAddress = APP_ADDRESS;

void Modbus_Init(void)
{
    currentAddress = APP_ADDRESS;
}

static uint16_t Modbus_CRC(uint8_t *buf, uint16_t len)
{
    uint16_t crc = 0xFFFF;

    for (uint16_t pos = 0; pos < len; pos++)
    {
        crc ^= buf[pos];

        for (int i = 0; i < 8; i++)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc >>= 1;
        }
    }
    return crc;
}

ModbusState_t Modbus_Process(void)
{
    uint16_t len = 0;

    if (HAL_UART_Receive(&huart1, rxBuffer, RX_BUFFER_SIZE, 10) == HAL_OK)
    {
        len = RX_BUFFER_SIZE;

        uint16_t crc_rx = (rxBuffer[len-1] << 8) | rxBuffer[len-2];
        uint16_t crc_calc = Modbus_CRC(rxBuffer, len - 2);

        if (crc_rx != crc_calc)
            return MODBUS_ERROR;

        uint8_t func = rxBuffer[1];

        switch (func)
        {
            case 0x06: // control
                if (rxBuffer[2] == 0x00 && rxBuffer[3] == 0x01)
                {
                    Flash_Erase_App();
                    currentAddress = APP_ADDRESS;
                }
                else if (rxBuffer[2] == 0x00 && rxBuffer[3] == 0xFF)
                {
                    return MODBUS_UPDATE_DONE;
                }
                break;

            case 0x10: // write multiple
            {
                uint16_t dataLen = rxBuffer[6];
                Flash_Write(currentAddress, &rxBuffer[7], dataLen);
                currentAddress += dataLen;
                HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
            }
            	break;
            case 0xA1:
				return MODBUS_GO_APP;

            default:
                return MODBUS_ERROR;
        }
    }

    return MODBUS_IDLE;
}
