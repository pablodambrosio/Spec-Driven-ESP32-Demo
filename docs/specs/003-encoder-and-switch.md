# Encoder and Switch

## Status

Status: COMPLETED

## Goal

Connect and read the rotary encoder and push switch, then prove that firmware
can detect rotation direction and switch presses reliably.

This spec covers input hardware bring-up only. It does not define menu
navigation or final UI behavior.

## Scope

### Included

- Encoder A/B wiring and firmware pin assignment.
- Push switch wiring and firmware pin assignment.
- GPIO input configuration.
- Rotation direction detection.
- Push switch press detection.
- Basic debounce behavior.
- Simple debug output proving events are detected.

### Not Included

- Menu navigation.
- PWM value editing.
- Full UI state machine behavior.
- Long-press or shortcut behavior unless needed for basic switch validation.
- Fast scroll - precise scroll

## Inputs

| Input | Source | Behavior |
| --- | --- | --- |
| Encoder A/B signals | Rotary encoder | Detects clockwise and counterclockwise rotation. |
| Switch signal | Encoder push switch | Detects button press and release events. |

## Outputs

| Output | Target | Behavior |
| --- | --- | --- |
| Rotation event | USB serial stdio or debug state | Reports detected rotation direction. |
| Switch event | USB serial stdio or debug state | Reports detected press and release events. |

## State

| State | Description |
| --- | --- |
| Encoder position | Tracks relative movement during bring-up testing. |
| Previous encoder state | Stores the previous A/B state for direction detection. |
| Switch state | Tracks debounced switch state. |

## Behavior

The firmware configures the encoder and switch pins as inputs, reads encoder
A/B transitions, determines rotation direction, and reports movement events.

The firmware also reads the push switch and reports debounced press and release
events. Bring-up output may go to USB serial, the display after display bring-up
is complete, or another simple debug path.

## Edge Cases

- Encoder contact bounce should not produce excessive false movement.
- Invalid A/B transitions should be ignored or handled safely.
- Switch bounce should not produce repeated press events.
- The input handling should not block either core permanently.

## Acceptance Criteria

- The encoder and switch wiring and pin assignments are documented.
- The firmware configures the encoder A/B pins as inputs.
- The firmware configures the switch pin as an input.
- Clockwise rotation produces a clear debug event.
- Counterclockwise rotation produces a clear debug event.
- Push switch presses and releases produce clear debug events.
- Basic debounce prevents obvious repeated events from one physical action.

## Implementation Notes

- Keep encoder and switch bring-up separate from menu behavior.
- Use pull-ups or pull-downs consistently with the selected wiring.
- Prefer a simple implementation that can be replaced or expanded by the later
  UI spec.
- Pin mapping: encoder CLK on GP8, encoder DT on GP9, encoder switch on GP10.
- Inputs use internal pull-ups. The switch is treated as active-low.
- Bring-up output uses USB serial only.
- The tested encoder reports one step per detent with two valid A/B transitions.

## Related Files

| Path | Purpose |
| --- | --- |
| `README.md` | Hardware overview and project notes. |
| `src/main.c` | Current firmware entry point. |
| `src/encoder.c` | Encoder and switch GPIO polling implementation. |
| `src/encoder.h` | Encoder and switch bring-up interface. |
| `docs/specs/002-display-bringup.md` | Prior output bring-up milestone. |

## Verification

- Build verified with the local Pico toolchain.
- Firmware flashed onto the RP2350-Zero.
- Clockwise rotation produces the expected debug event.
- Counterclockwise rotation produces the expected debug event.
- Push switch press and release events are detected reliably.
- Basic debounce prevents obvious repeated switch events.

## Open Questions

- None.
