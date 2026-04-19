/*
 * modbus_if.h
 *
 *  Created on: Apr 19, 2026
 *      Author: CANAR
 */

#ifndef BOOTLOADER_MODBUS_IF_H_
#define BOOTLOADER_MODBUS_IF_H_

#include <stdint.h>

typedef enum
{
    MODBUS_IDLE = 0,
    MODBUS_RECEIVING,
    MODBUS_WRITING,
    MODBUS_UPDATE_DONE,
    MODBUS_GO_APP,
    MODBUS_ERROR
} ModbusState_t;

void Modbus_Init(void);
ModbusState_t Modbus_Process(void);

#endif /* BOOTLOADER_MODBUS_IF_H_ */
