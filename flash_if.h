/*
 * flash_if.h
 *
 *  Created on: Apr 19, 2026
 *      Author: CANAR
 */

#ifndef BOOTLOADER_FLASH_IF_H_
#define BOOTLOADER_FLASH_IF_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>

HAL_StatusTypeDef Flash_Write(uint32_t address, uint8_t *data, uint16_t length);
void Flash_Erase_App(void);

#endif /* BOOTLOADER_FLASH_IF_H_ */
