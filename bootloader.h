/*
 * bootloader.h
 *
 *  Created on: Apr 19, 2026
 *      Author: CANAR
 */

#ifndef BOOTLOADER_BOOTLOADER_H_
#define BOOTLOADER_BOOTLOADER_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>

#define APP_ADDRESS 0x08004000

void Bootloader_Run(void);
void JumpToApplication(void);

#endif /* BOOTLOADER_BOOTLOADER_H_ */
