# Display Bring-up

## Status

Status: COMPLETED

## Goal

Connect and initialize the display hardware, then prove that the firmware can
render simple output to it.

This spec covers display hardware bring-up only. It establishes that the display
is wired, configured, and usable before any full UI behavior is designed.

## Scope

### Included

- Display wiring and firmware pin assignment.
- Display communication peripheral setup.
- Display driver or library selection.
- Display initialization.
- Clearing the display.
- Rendering a simple test pattern or text.

### Not Included

- GUI library
- Menu behavior.
- Encoder navigation.
- PWM value display.
- UI state machine behavior.
- Final display layout or styling.

## Inputs

| Input | Source | Behavior |
| --- | --- | --- |
| Device boot | RP2350-Zero reset or power-on | Initializes the display hardware and driver. |

## Outputs

| Output | Target | Behavior |
| --- | --- | --- |
| Display init sequence | Display module | Puts the display into a usable state. |
| Test rendering | Display module | Shows a simple visible proof that rendering works. |
| Debug output | USB serial stdio | Reports display bring-up progress or failure. |

## State

| State | Description |
| --- | --- |
| Display initialized | Tracks whether display initialization completed successfully. |

## Behavior

On boot, the firmware configures the display communication pins and peripheral,
initializes the display driver, clears the screen, and renders a simple test
pattern or text.

The display bring-up code should be minimal and focused on proving the hardware
path works.

## Edge Cases

- If the display is not connected, firmware should continue running and report
  the failure over USB serial where possible.
- Display initialization should not block the firmware forever.
- The test output should be simple enough to visually confirm on the hardware.

## Acceptance Criteria

- The display wiring and pin assignments are documented.
- The firmware configures the required display communication peripheral.
- The firmware initializes the display on boot.
- The firmware clears the display.
- The firmware renders a visible test pattern or text.
- Display bring-up status is visible through USB serial or another simple debug
  path.

## Implementation Notes

- Keep display bring-up separate from full UI behavior.
- Prefer a small, proven display driver or library if one is available.
- Document the selected display module, interface type, and pin mapping before
  implementation.
- Selected module: 0.96 inch SSD1306 OLED, 128 x 64 pixels.
- Interface: I2C using `i2c0`.
- Pin mapping: SDA on GP0, SCL on GP1.
- I2C address: `0x3C`.

## Related Files

| Path | Purpose |
| --- | --- |
| `README.md` | Hardware overview and project notes. |
| `src/main.c` | Current firmware entry point. |
| `src/display.c` | SSD1306 I2C bring-up implementation. |
| `src/display.h` | Display bring-up interface. |

## Verification

- Build verified with the local Pico toolchain.
- Firmware flashed onto the RP2350-Zero.
- Display powers on and initializes.
- Display shows the expected test pattern: border rectangle, diagonal cross
  lines, and lower striped blocks.
- Firmware uses bounded I2C write timeouts so display writes do not block
  forever if the display is disconnected.

## Open Questions

- None.
