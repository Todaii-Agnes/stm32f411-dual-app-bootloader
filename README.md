# STM32F411 Dual-Application Bootloader

A bare-metal firmware project for the STM32F411VETx that uses a button to select one of two independently linked applications at reset. Each application blinks a different LED, making the selected flash slot visible on the board.

## Design

The bootloader reads GPIO PA0 and uses the selected application's vector table to find its reset entry point. Each firmware image has its own STM32CubeIDE project and linker script. The linker scripts reserve the first three 16 KiB flash sectors for the three images.

| Project | Flash start | Slot size | Behavior |
| --- | --- | --- | --- |
| [Bootloader](Bootloader) | `0x08000000` | 16 KiB | Samples PA0 and selects an application |
| [App1](App1) | `0x08004000` | 16 KiB | PA0 high. Blinks the red LED on PD14 |
| [App2](App2) | `0x08008000` | 16 KiB | PA0 low. Blinks the green LED on PD12 |

The application and bootloader GPIO logic accesses peripheral registers directly. STM32 HAL provides initialization and application delays. The [register-level examples](examples) cover flash, GPIO, UART, and the independent watchdog as standalone study notes.

## Build and flash

1. In STM32CubeIDE, open **File → Import → General → Existing Projects into Workspace** and select the repository root. Import all three projects.
2. Build each project using its `STM32F411VETX_FLASH.ld` linker script. Each build produces a separate ELF file.
3. Connect an ST-LINK and program all three ELF files with STM32CubeProgrammer. Use their linked addresses and avoid a full chip erase between images.
4. Reset the board with PA0 high to select App1, then repeat with PA0 low to select App2. Observe the LED on the expected pin.

## Verification and limitations

The flash addresses above were checked against the linker scripts. The published revision has yet to be rebuilt or verified on hardware.

The current handoff calls the selected application's reset handler directly. A complete Cortex-M handoff needs to load the application's Main Stack Pointer (MSP), relocate the Vector Table Offset Register (VTOR), and account for interrupt state left by the bootloader. The current implementation is a prototype for studying MCU startup and fixed flash layouts.

The bundled CMSIS and STM32 HAL components carry their original license notices under each project's `Drivers/` directory.
