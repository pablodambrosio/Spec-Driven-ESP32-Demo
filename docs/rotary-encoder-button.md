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
The release callback receives the completed press type, so application code can
tell whether the released hold was short or long without recomputing timing.

## Switch API

The switch API is exposed by `src/encoder.h` as part of the rotary encoder
input library. Application code registers callbacks with `encoder_init()` and
then calls `encoder_poll()` regularly from the input task.

```c
typedef enum {
    ENCODER_PRESS_SHORT,
    ENCODER_PRESS_LONG,
} encoder_press_type_t;

typedef void (*encoder_button_callback_t)(void *context);
typedef void (*encoder_button_release_callback_t)(
    encoder_press_type_t press_type,
    void *context);

typedef struct {
    encoder_scroll_callback_t on_scroll;
    encoder_button_callback_t on_press;
    encoder_button_release_callback_t on_release;
    encoder_button_callback_t on_short_press;
    encoder_button_callback_t on_long_press;
    void *context;
} encoder_event_t;
```

### Initialization

Call `encoder_init()` once before polling. Passing `NULL` disables all
callbacks while still configuring the encoder and switch GPIO pins.

```c
const encoder_event_t callbacks = {
    .on_press = handle_press,
    .on_release = handle_release,
    .on_short_press = handle_short_press,
    .on_long_press = handle_long_press,
    .context = app_context,
};

encoder_init(&callbacks);
```

`encoder_init()` configures the switch input on GP10 with the internal pull-up
enabled. The switch is active-low, so a pressed switch reads as logic low.

### Polling

Call `encoder_poll()` frequently from the firmware task that owns input
handling. The current firmware polls every 1 ms.

```c
while (true) {
    encoder_poll();
    sleep_ms(1);
}
```

The switch API is polling-based and does not block. Debounce and long-press
timing are computed from the Pico SDK millisecond boot timer.

### Callback Events

| Callback | When it fires | Arguments |
| --- | --- | --- |
| `on_press` | After a released-to-pressed transition remains stable for 25 ms | `context` |
| `on_release` | After a pressed-to-released transition remains stable for 25 ms | Completed `encoder_press_type_t`, `context` |
| `on_short_press` | After release, when the press duration was shorter than 700 ms | `context` |
| `on_long_press` | While still held, once the press reaches 700 ms | `context` |

The `context` pointer is copied from `encoder_event_t.context` and passed back
unchanged. Use it to pass application state into callbacks without relying on
globals.

### Event Order

Short press sequence:

```text
on_press
on_release(ENCODER_PRESS_SHORT)
on_short_press
```

Long press sequence:

```text
on_press
on_long_press
on_release(ENCODER_PRESS_LONG)
```

If the switch is released after the long-press threshold but before
`on_long_press` has run, `on_release()` still reports `ENCODER_PRESS_LONG`.
This can happen if `encoder_poll()` is delayed past the threshold.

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

The firmware reports input through callbacks. The scroll callback receives
direction, step amount, fast-scroll state, and the relative encoder position.

Planned defaults:

| Setting | Value |
| --- | --- |
| Normal scroll step | 1 |
| Fast scroll step | 10 |
| Fast-scroll window | 10 ms between logical detents |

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
