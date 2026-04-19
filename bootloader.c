/*
 * bootloader.c
 *
 *  Created on: Apr 19, 2026
 *      Author: CANAR
 */


#include "bootloader.h"
#include "flash_if.h"
#include "modbus_if.h"

typedef void (*pFunction)(void);

void JumpToApplication(void) {
    uint32_t appStack = *(volatile uint32_t*)APP_ADDRESS;
    uint32_t appEntry = *(volatile uint32_t*)(APP_ADDRESS + 4);

    pFunction JumpToApp = (pFunction)appEntry;

    __disable_irq();
    __set_MSP(appStack);

    SCB->VTOR = APP_ADDRESS;

    JumpToApp();
}
#define APP_ADDRESS 0x08004000

uint8_t IsAppValid(void) {
    uint32_t sp = *(uint32_t*)APP_ADDRESS;

    // RAM aralığında mı?
    if (sp >= 0x20000000 && sp <= 0x20005000)
        return 1;

    return 0;
}
void Bootloader_Run(void) {
    Modbus_Init();

    uint32_t timeout = HAL_GetTick();

    while (1) {
        switch(Modbus_Process()) {
        	case MODBUS_UPDATE_DONE:
        		JumpToApplication();
        		break;
        	case MODBUS_GO_APP:
        		JumpToApplication();
        		break;
        	default:
        		break;
        }
        // timeout sonrası sadece valid ise jump
        if ((HAL_GetTick() - timeout) > 300) {
        	timeout = HAL_GetTick();
        	HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        }
    }
}
