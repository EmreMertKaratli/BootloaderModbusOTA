# STM32 Bootloader with Modbus OTA

This project is an STM32 bootloader that receives firmware over Modbus and writes it to flash memory. It is designed for STM32F1-series devices and uses the STM32 HAL library.

## Project Structure

- `bootloader.c` / `bootloader.h`
  - Implements the bootloader main loop, application validity check, and jump-to-application logic.
  - Uses `APP_ADDRESS = 0x08004000` as the start address for the user application.

- `modbus_if.c` / `modbus_if.h`
  - Handles Modbus packet reception over UART.
  - Supports OTA firmware upload commands and boot control commands.

- `flash_if.c` / `flash_if.h`
  - Performs flash erase and program operations.
  - Writes application data to flash in half-word increments.

## Bootloader Behavior

1. Initialize Modbus via `Modbus_Init()`.
2. Enter a loop that processes incoming Modbus packets in `Bootloader_Run()`.
3. If a firmware update completes or a command to run the application arrives, the bootloader jumps to the application at `0x08004000`.
4. The bootloader also toggles `GPIOC PIN 13` as a heartbeat/indicator while waiting.

## Supported Modbus Commands

The current implementation recognizes these Modbus requests:

- Function `0x06` (single register write)
  - `0x0001` payload: erase application area and reset the current flash write address.
  - `0x00FF` payload: signal that the update is complete and jump to the application.

- Function `0x10` (write multiple registers)
  - Writes received firmware data into flash at the current application offset.
  - Increments the current flash write address after each block.

- Custom function `0xA1`
  - Triggers an immediate jump to the application without an update.

## Flash Layout

- Application base address: `0x08004000`
- The bootloader erases flash pages starting at `APP_ADDRESS`.
- `Flash_Erase_App()` currently erases 60 pages; adjust as needed for target flash size.

## Notes

- The app validity check verifies the initial stack pointer is inside RAM.
- The bootloader uses the vector table relocation (`SCB->VTOR = APP_ADDRESS`) before jumping.
- `HAL_UART_Receive()` is used in polling mode with a 10 ms timeout.

## Build and Use

- Open the STM32CubeIDE project in the `BootloaderModbusOTA` workspace.
- Ensure the target MCU matches the `stm32f1xx_hal` configuration.
- Implement or configure `huart1` and GPIO settings in the HAL-generated code.
- Upload new application firmware via the Modbus OTA protocol supported by this bootloader.

## License

Add project-specific licensing information here if needed.
