/*
 * flash_if.c
 *
 *  Created on: Apr 19, 2026
 *      Author: CANAR
 */


#include "flash_if.h"
#include "bootloader.h"

HAL_StatusTypeDef Flash_Write(uint32_t address, uint8_t *data, uint16_t length)
{
    HAL_FLASH_Unlock();

    for (uint16_t i = 0; i < length; i += 2)
    {
        uint16_t halfword = data[i] | (data[i+1] << 8);

        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,
                              address + i,
                              halfword) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return HAL_ERROR;
        }
    }

    HAL_FLASH_Lock();
    return HAL_OK;
}

void Flash_Erase_App(void)
{
    FLASH_EraseInitTypeDef eraseInit;
    uint32_t pageError;

    eraseInit.TypeErase = FLASH_TYPEERASE_PAGES;
    eraseInit.PageAddress = APP_ADDRESS;
    eraseInit.NbPages = 60; // Flash boyutuna göre ayarla

    HAL_FLASH_Unlock();
    HAL_FLASHEx_Erase(&eraseInit, &pageError);
    HAL_FLASH_Lock();
}
