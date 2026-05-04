# Rotary Encoder and Button

This document is the canonical project reference for the rotary encoder and
integrated push button. Keep wiring, electrical assumptions, and input behavior
details here so the README can stay high level.

## Hardware

| Item | Value |
| --- | --- |
| Module | KY-040 rotary encoder module |
| Encoder signals | CLK and DT quadrature outputs |
| Switch signal | Momentary push button |
| Firmware role | Menu navigation and value selection |

## Pin Mapping

| Module Signal | MCU Pin | Function | Direction | Pull-up | Notes |
| --- | --- | --- | --- | --- | --- |
| CLK | GP8 | Encoder A/CLK | IN | Internal enabled | Quadrature input |
| DT | GP9 | Encoder B/DT | IN | Internal enabled | Quadrature input |
| SW | GP10 | Button | IN | Internal enabled | Active-low switch input |

The tested encoder reports one logical step per detent when the firmware counts
two valid A/B transitions.

## Button Behavior

| Event | Meaning |
| --- | --- |
| Press | Debounced transition from released to pressed |
| Release | Debounced transition from pressed to released |
| Short press | Press and release shorter than the long-press threshold |
| Long press | Press held at or beyond the long-press threshold |

Planned defaults:

| Setting | Value |
| --- | --- |
| Debounce time | 25 ms |
| Long-press threshold | 700 ms |

Short and long press are semantic events for the application layer. Raw press
and release events may still be exposed for diagnostics.

## Rotation Behavior

| Event | Meaning |
| --- | --- |
| Scroll up | One clockwise logical encoder step |
| Scroll down | One counterclockwise logical encoder step |
| Fast scroll up | Clockwise movement fast enough to request accelerated stepping |
| Fast scroll down | Counterclockwise movement fast enough to request accelerated stepping |

The input library should report an application step amount with each scroll
event. Normal scrolling uses a step amount of `1`. Fast scrolling may use a
larger amount, such as `10`, so a quick twist can move through larger numeric
ranges efficiently.

Planned defaults:

| Setting | Value |
| --- | --- |
| Normal scroll step | 1 |
| Fast scroll step | 10 |
| Fast-scroll window | 120 ms between logical detents |

Fast-scroll detection should be based on logical encoder steps, not raw A/B
edges, so contact bounce and encoder model differences do not leak into
application behavior.

## Design Notes

- GPIO handling should remain separate from menu behavior.
- The input layer should emit clear events instead of directly editing PWM or UI
  state.
- Invalid quadrature transitions should be ignored safely.
- Button debounce and encoder decoding should not block either core.
- Timing constants should be easy to tune after hardware testing.

## Related Specs

- [003 Encoder and Switch](specs/003-encoder-and-switch.md)
- [004 Rotary Encoder and Switch Library](specs/004-rotary-encoder-switch-library.md)
