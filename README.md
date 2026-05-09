# PWM Driver Firmware

Firmware project for a PWM driver.

## Overview

This repository contains the firmware source and supporting documentation for
controlling a PWM driver. The project is currently organized as a lightweight
starting point for implementation.

The device will support controlling up to 6 PWM signals.

## Hardware Components

| Component | Part / Model | Purpose | Notes | Link |
| --- | --- | --- | --- | --- |
| Microcontroller | RP2350-Zero | Generates PWM control signals, interfaces with the I2C display, and handles the rotary encoder switch | RP2350 using the Zero board from Waveshare | [Waveshare RP2350-Zero](https://www.waveshare.com/wiki/RP2350-Zero) |
| Rotary Encoder | KY-040 | Provides user input for menu navigation and value selection | KY-040 from AZDelivery | [AZDelivery KY-040 rotary encoder module](https://www.az-delivery.de/en/products/drehimpulsgeber-modul?variant=8159936118880) |
| Display | SSD1306 | Displays the selected PWM port, status, configuration, and menu information | 0.96 inch OLED SSD1306 display I2C 128 x 64 pixels | [AZDelivery 0.96 inch OLED SSD1306 display](https://www.az-delivery.de/en/products/0-96zolldisplay) |

## Project Structure

```text
.
|-- CMakeLists.txt
|-- cmake/    CMake helper files
|-- docs/     Project notes and documentation
|-- lib/      External libraries and submodules
|-- src/      Firmware source code
`-- README.md
```

## Documentation

- [User Interface Spec](docs/user-interface.md)
- [Spec-Driven Development](docs/spec-driven-development.md)
- [Spec Index](docs/specs/000-spec-index.md)
- [Project Setup Spec](docs/specs/001-project-setup.md)
- [U8g2 Display Library Integration Spec](docs/specs/005-u8g2-display-library-integration.md)
- [Rotary Encoder and Button](docs/rotary-encoder-button.md)

## Pinout

| Signal | MCU Pin | Function     | Direction | Pull-up                  | Peripheral |
|--------|---------|--------------|-----------|--------------------------|------------|
| GP0    | 0       | I2C SDA      | IN/OUT    | External (required)      | Display    |
| GP1    | 1       | I2C SCL      | IN/OUT    | External (required)      | Display    |
| GP2    | 2       | PWM 1        | OUT       | None                     | Connector  |
| GP3    | 3       | PWM 2        | OUT       | None                     | Connector  |
| GP4    | 4       | PWM 3        | OUT       | None                     | Connector  |
| GP5    | 5       | PWM 4        | OUT       | None                     | Connector  |
| GP6    | 6       | PWM 5        | OUT       | None                     | Connector  |
| GP7    | 7       | PWM 6        | OUT       | None                     | Connector  |
| GP8    | 8       | Encoder CLK  | IN        | See rotary encoder docs  | Encoder    |
| GP9    | 9       | Encoder DT   | IN        | See rotary encoder docs  | Encoder    |
| GP10   | 10      | Button       | IN        | See rotary encoder docs  | User Input |

Rotary encoder and button wiring, pull-up, debounce, long-press, and fast-scroll
behavior are documented in [Rotary Encoder and Button](docs/rotary-encoder-button.md).

![RP2350-Zero board pin detail](docs/imgs/RP2350-Zero-details.png)

## Development

Language: C

This project setup was created and verified on Windows using the Raspberry Pi
Pico VS Code extension and its managed `.pico-sdk` toolchain layout. The
`.vscode/` folder is intentionally part of the project so the local workflow
stays consistent with this setup.

### Requirements

- CMake 3.13 or newer
- ARM GNU toolchain
- Raspberry Pi Pico SDK 2.x with RP2350 support
- `PICO_SDK_PATH` set to the local Pico SDK checkout
- Git submodules initialized for external libraries

### Build

From the project root:

```powershell
git submodule update --init --recursive
cmake -S . -B build -G Ninja -DPICO_BOARD=waveshare_rp2350_zero
cmake --build build
```

The default board target is `pico2`, which uses the RP2350 platform. If your
Pico SDK installation includes a more specific RP2350-Zero board definition,
pass it with `-DPICO_BOARD=<board-name>`.

The build produces firmware artifacts in `build/`, including
`build/pwm-driver.uf2`.

### Flash

Put the RP2350-Zero into BOOTSEL mode, then copy `build/pwm-driver.uf2` to the
mounted mass-storage device.

After flashing, open the USB serial port from the host computer. The firmware
prints startup messages for the peripherals/control task and the UI task.

### Strategy

Rather than using an RTOS, the firmware will separate functionality across 2 cores in bare-metal fashion.

For debugging, `stdio` should be attached to the UART/USB interface.

### Display Rendering

The SSD1306 OLED is rendered through U8g2, included as a Git submodule under
`lib/u8g2`. The project currently uses a local Pico SDK I2C adapter in
`src/display.c` for the display wiring on GP0/GP1.

### Multicore Strategy

Core task separation:

Core 0: hardware/control

- encoder polling CLK/DATA (Rotary Encoder)
- switch debounce (Rotary Encoder)
- PWM outputs
- main state machine

Core 1: UI

- I2C display
- screen/menu rendering
- periodic status updates

## Status

Initial firmware repository setup.
