# Rotary Encoder and Switch Library

## Status

Status: COMPLETED

## Goal

Replace the bring-up-only encoder polling with a reusable rotary encoder and
switch input library that emits application-level events.

The library should support short press, long press, scroll up, scroll down, and
fast scrolling with accelerated step amounts.

## Scope

### Included

- Reusable encoder and switch input API.
- GPIO initialization for the existing encoder and switch pins.
- Debounced button press and release tracking.
- Short-press event detection.
- Long-press event detection.
- Clockwise and counterclockwise scroll event detection.
- Fast-scroll detection.
- Normal and accelerated scroll step amounts.
- Simple debug output proving each event type.
- Documentation link to the rotary encoder and button reference.

### Not Included

- Final menu navigation behavior.
- PWM value editing behavior.
- Display rendering of input events beyond optional diagnostics.
- User-configurable acceleration curves.
- Precise high-speed scroll physics.

## Inputs

| Input | Source | Behavior |
| --- | --- | --- |
| Encoder CLK/DT | Rotary encoder | Produces scroll up or scroll down events. |
| Encoder speed | Rotary encoder timing | Produces accelerated scroll events when detents arrive quickly. |
| Switch press/release | Encoder push switch | Produces short press or long press events. |

## Outputs

| Output | Target | Behavior |
| --- | --- | --- |
| Scroll event | Application/debug state | Reports direction and step amount. |
| Fast scroll event | Application/debug state | Reports direction with accelerated step amount. |
| Short press event | Application/debug state | Reports a completed short press. |
| Long press event | Application/debug state | Reports a long press once per hold. |
| Release event | Application/debug state | Reports release with short or long press classification. |
| Raw debug output | USB serial stdio | Prints events during hardware verification. |

## State

| State | Description |
| --- | --- |
| Encoder position | Tracks relative logical movement. |
| Previous encoder state | Stores the previous A/B state for decoding. |
| Last scroll time | Tracks time between logical detents for fast-scroll detection. |
| Switch debounced state | Tracks stable pressed or released state. |
| Switch press time | Tracks held duration for short/long press classification. |
| Long press reported | Prevents repeated long-press events during one hold. |

## Behavior

The library initializes the encoder and switch pins, polls the GPIO inputs, and
emits input events through registered callbacks without blocking.

Clockwise rotation produces a scroll up event. Counterclockwise rotation
produces a scroll down event. Normal scrolling reports a step amount of `1`.
If the time between logical encoder detents is below the fast-scroll threshold,
the event reports an accelerated step amount, initially `10`.

The switch is active-low and debounced. A press and release shorter than the
long-press threshold produces a short-press event. Holding the switch for at
least the long-press threshold produces one long-press event before release.
The release after a long press should not also produce a short-press event.

## Edge Cases

- Encoder contact bounce should not produce excessive false movement.
- Invalid A/B transitions should be ignored safely.
- Slow single-detent movement should remain precise at one step per click.
- Fast scrolling should accelerate movement without losing direction.
- Switch bounce should not produce repeated short or long press events.
- Long press should be emitted once per physical hold.
- Polling should not block either core permanently.

## Acceptance Criteria

- Rotary encoder and button details are documented outside the README.
- README links to the canonical rotary encoder and button document.
- The firmware exposes a reusable callback-based input event API.
- Clockwise movement emits scroll up events.
- Counterclockwise movement emits scroll down events.
- Slow movement emits step amount `1`.
- Fast movement emits accelerated step amount `10`.
- Short button presses emit short-press events.
- Long button holds emit long-press events.
- Button release after a long press does not also emit a short press.
- Release events identify whether the completed hold was short or long.
- Firmware builds successfully.
- Hardware verification confirms all event types over USB serial.

## Implementation Notes

- Canonical hardware and behavior reference:
  `docs/rotary-encoder-button.md`.
- Current pins: CLK on GP8, DT on GP9, switch on GP10.
- Inputs use internal pull-ups.
- Switch is active-low.
- Initial long-press threshold: 700 ms.
- Verified fast-scroll threshold: 10 ms between logical detents.
- Initial normal scroll step: `1`.
- Initial fast scroll step: `10`.
- Keep the event API independent from UI or PWM state.

## Related Files

| Path | Purpose |
| --- | --- |
| `README.md` | High-level project overview and links. |
| `docs/rotary-encoder-button.md` | Canonical encoder and button reference. |
| `src/encoder.c` | Current bring-up implementation to evolve into the library. |
| `src/encoder.h` | Callback-based input event API. |
| `src/main.c` | Temporary debug output during verification. |

## Verification

- Build verified with the local Pico toolchain.
- Firmware flashed onto the RP2350-Zero.
- Slow clockwise rotation produces scroll up with step `1`.
- Slow counterclockwise rotation produces scroll down with step `1`.
- Fast rotation produces accelerated scroll events with step `10`.
- Short press is detected.
- Long press is detected.
- Release after long press does not emit short press.
- Fast-scroll sensitivity verified with a 10 ms threshold.

## Open Questions

- Should scroll up/down direction inversion become a configuration option later?
