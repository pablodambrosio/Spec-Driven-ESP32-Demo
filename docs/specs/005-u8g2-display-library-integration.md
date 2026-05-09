# U8g2 Display Library Integration

## Status

Status: COMPLETED

## Goal

Replace the project-specific SSD1306 drawing code with U8g2 as the display
rendering backend.

This keeps the existing display bring-up behavior while proving that the
firmware can render text and graphics through a reusable monochrome display
library.

## Scope

### Included

- Add U8g2 as a project dependency.
- Build the required U8g2 C sources with the firmware.
- Keep the existing SSD1306 I2C hardware path.
- Provide a Pico SDK I2C byte callback for U8g2.
- Render a simple bring-up screen using multiple font sizes.
- Keep display initialization behind the existing `display_bringup_run()` API.
- Preserve bounded I2C write timeouts.

### Not Included

- Final UI state machine.
- Menu navigation.
- PWM value rendering.
- Encoder-driven screen updates.
- Display theme or reusable widget API.
- U8g2 input widgets or menu helpers.

## Inputs

| Input | Source | Behavior |
| --- | --- | --- |
| Device boot | RP2350-Zero reset or power-on | Initializes U8g2 and renders a display proof screen. |

## Outputs

| Output | Target | Behavior |
| --- | --- | --- |
| U8g2 display init | SSD1306 OLED | Puts the display into a usable state through U8g2. |
| Bring-up screen | SSD1306 OLED | Shows text, a progress-style bar, and large status text. |
| Debug output | USB serial stdio | Reports display bring-up success or failure. |

## State

| State | Description |
| --- | --- |
| U8g2 instance | Local display object used during bring-up rendering. |
| I2C transfer buffer | Small byte buffer used by the U8g2 Pico I2C callback. |
| I2C status | Tracks whether any display write failed during bring-up. |

## Behavior

On boot, core 1 calls `display_bringup_run()`. The display module configures
U8g2 for a 128x64 SSD1306 display over I2C, sets the display address to `0x3C`,
initializes the panel, clears it, and renders the bring-up page.

The U8g2 page uses multiple fonts to prove that the selected library supports
different text sizes on the OLED.

The Pico SDK I2C adapter batches U8g2 byte messages into bounded I2C writes.
If a write fails or times out, display bring-up returns `false` so the firmware
can report failure through USB serial.

## Edge Cases

- If the display is disconnected, I2C writes should time out instead of hanging
  forever.
- The firmware should continue running if display bring-up fails.
- U8g2 integration should not change encoder or switch input behavior.
- The implementation should avoid depending on U8g2's SPI-only Pico HAL because
  this project uses I2C.

## Acceptance Criteria

- U8g2 is available under `lib/u8g2`.
- `.gitmodules` records the U8g2 submodule.
- The firmware builds U8g2 from CMake.
- The display uses U8g2 for SSD1306 initialization and rendering.
- The bring-up screen renders at least two different font sizes.
- The existing `display_bringup_run()` public API remains available.
- Firmware builds successfully.
- Hardware verification confirms visible U8g2 output on the SSD1306 display.

## Implementation Notes

- U8g2 is added as a Git submodule:
  `https://github.com/olikraus/u8g2.git`.
- Selected setup function:
  `u8g2_Setup_ssd1306_i2c_128x64_noname_1`.
- Selected display: 0.96 inch SSD1306 OLED, 128 x 64 pixels.
- Interface: I2C using `i2c0`.
- Pin mapping: SDA on GP0, SCL on GP1.
- I2C address: `0x3C`.
- The project uses a local Pico SDK I2C callback in `src/display.c`.
- Fresh checkouts need:
  `git submodule update --init --recursive`.

## Related Files

| Path | Purpose |
| --- | --- |
| `.gitmodules` | Records the U8g2 submodule. |
| `CMakeLists.txt` | Adds U8g2 sources and include directory to the firmware target. |
| `lib/u8g2` | Vendored U8g2 dependency as a Git submodule. |
| `src/display.c` | U8g2 SSD1306 I2C display implementation. |
| `src/display.h` | Display bring-up interface. |
| `src/main.c` | Core 1 calls display bring-up and reports status. |

## Verification

- Build verified with the local Pico toolchain.
- Firmware artifact produced at `build/pwm-driver.uf2`.
- U8g2 POC was flashed and visually confirmed on the SSD1306 display.
- Master integration builds successfully after replacing the handwritten
  SSD1306 drawing path.

## Open Questions

- Should the future UI layer depend directly on U8g2, or should it draw through
  a small project-owned renderer abstraction?
