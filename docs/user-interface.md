# User Interface

## Overview

The device uses a 128x64 OLED display, a rotary encoder, and the encoder's
integrated push button. The interface is designed for quick control of up to 6
PWM channels independently.

The main screen controls either duty cycle or pulse width. Settings screens are
used to change the active control mode and PWM frequency.

## Inputs

### Rotary Encoder

The rotary encoder is the primary navigation and value adjustment input.

| Context | Clockwise | Counter-clockwise |
| --- | --- | --- |
| Main screen value modification | Increase selected value | Decrease selected value |
| Main screen channel selection | Next channel | Previous channel |
| Settings value modification | Increase value or next option | Decrease value or previous option |
| Settings selection | Next setting | Previous setting |

### Push Button

The push button is integrated into the rotary encoder.

| Action | Behavior |
| --- | --- |
| Short press | Confirm the current state or move to the next selection state |
| Long press | Enter channel settings or return to the main screen |

Recommended timing:

| Press type | Duration |
| --- | --- |
| Short press | Less than 700 ms |
| Long press | 700 ms or longer |

## Display

The OLED display has a resolution of 128x64 pixels.

### Layout

| Area | Description |
| --- | --- |
| Header bar | Shows the active PWM channel and current screen or frequency |
| Content area | Shows the editable value or selected setting |
| Units | Shows `%`, `ms`, or `Hz` depending on the active screen |

The header should remain compact so the selected value stays readable at a
glance. Large numeric values should be rendered using the largest font that fits
within the content area.

## Screens

### Main Screen - Duty Cycle

![Main screen duty cycle](imgs/main-screen.png)

The main duty-cycle screen controls the duty cycle of the selected PWM channel.

| Field | Example | Description |
| --- | --- | --- |
| Channel | `PWM 0` | Active PWM output channel |
| Frequency | `50000 Hz` | Current PWM frequency |
| Value | `100.00 %` | Duty cycle for the selected channel |

Behavior:

- Rotate the encoder to increase or decrease duty cycle.
- Short press to switch to channel selection.
- Long press to switch to the selected channel's settings screen.
- Clamp the duty-cycle value between `0.00 %` and `100.00 %`.

### Main Screen - Pulse Width

![Main screen pulse width](imgs/main-screen-pulse-width.png)

The pulse-width screen controls the pulse width of the selected PWM channel.

| Field | Example | Description |
| --- | --- | --- |
| Channel | `PWM 0` | Active PWM output channel |
| Frequency | `50000 Hz` | Current PWM frequency |
| Value | `100.00 ms` | Pulse width for the selected channel |

Behavior:

- Rotate the encoder to increase or decrease pulse width.
- Short press to switch to channel selection.
- Long press to switch to the selected channel's settings screen.
- Clamp pulse width to the valid range for the configured PWM frequency.

### Main Screen States

#### Value Modification

In value modification state, the main content value is active. The value is
either duty cycle or pulse width, depending on the selected channel mode.

| Input | Behavior |
| --- | --- |
| Rotation | Increase or decrease the active value |
| Short press | Switch to channel selection state |
| Long press | Switch to the selected channel's settings screen |

#### Channel Selection

In channel selection state, the active PWM channel is selected before returning
to value editing or opening settings.

| Input | Behavior |
| --- | --- |
| Rotation | Scroll through channels |
| Short press | Select the channel and return to value modification state |
| Long press | Select the channel and go to the channel settings screen |

### Settings Screen - Mode Selection

![Settings screen mode selection](imgs/settings-screen-mode-selection.png)

The mode selection screen selects which value the main screen edits.

| Field | Example | Description |
| --- | --- | --- |
| Channel | `PWM 0` | Channel affected by the setting |
| Setting | `Mode` | Current settings category |
| Value | `Duty` | Selected control mode |

Available modes:

| Mode | Main screen unit | Description |
| --- | --- | --- |
| Duty | `%` | Adjust the duty cycle directly |
| Pulse Width | `ms` | Adjust the output pulse width directly |

Behavior:

- Rotate the encoder to cycle through available modes.
- Short press to go to setting selection.
- Long press to return to the main screen value modification state.

### Settings Screen - Frequency

![Settings screen frequency](imgs/settings-screen-freq.png)

The frequency settings screen changes the PWM frequency for the selected channel.

| Field | Example | Description |
| --- | --- | --- |
| Channel | `PWM 0` | Channel affected by the setting |
| Setting | `Freq.` | Frequency setting |
| Value | `50000 Hz` | Selected PWM frequency |

Behavior:

- Rotate the encoder to increase or decrease frequency.
- Short press to go to setting selection.
- Long press to return to the main screen value modification state.
- Clamp frequency to the supported timer range.

### Settings Screen States

#### Value Modification

In settings value modification state, the selected setting is active.

| Input | Behavior |
| --- | --- |
| Rotation | Modify the selected setting value |
| Short press | Go to setting selection state |
| Long press | Return to the main screen value modification state |

Value behavior:

| Selected setting | Rotation behavior |
| --- | --- |
| Frequency | Increase or decrease the PWM frequency |
| Mode | Cycle through mode options: `Duty`, `Pulse Width` |

#### Setting Selection

In setting selection state, the encoder chooses which channel setting will be
modified next.

| Input | Behavior |
| --- | --- |
| Rotation | Scroll through settings, such as `Freq.` and `Mode` |
| Short press | Select the highlighted setting and return to settings value modification state |
| Long press | Return to the main screen value modification state |

## Navigation Flow

```text
Main screen
  value modification
    |-- rotation: increase/decrease value (duty or pulse width)
    |-- short press: channel selection
    `-- long press: channel settings screen

  channel selection
    |-- rotation: scroll through channels
    |-- short press: select channel, return to value modification
    `-- long press: select channel, go to channel settings screen

Settings
  value modification
    |-- rotation: modify selected setting
    |-- short press: setting selection
    `-- long press: main screen value modification

  setting selection
    |-- rotation: scroll through settings
    |-- short press: select setting, return to value modification
    `-- long press: main screen value modification
```

## State Requirements

The UI should track the following state:

| State | Description |
| --- | --- |
| Active channel | Selected PWM channel, from `PWM 0` to `PWM 5` |
| Control mode | Duty-cycle mode or pulse-width mode |
| Duty cycle | Duty-cycle value per channel |
| Pulse width | Pulse-width value per channel |
| Frequency | PWM frequency per channel |
| Current screen | Main screen or settings screen |
| Main screen state | Value modification or channel selection |
| Settings screen state | Value modification or setting selection |
| Selected setting | Active channel setting, such as frequency or mode |

## Rendering Requirements

- Keep all text within the 128x64 display boundary.
- Use a horizontal divider between the header and main content area.
- Prefer large numeric text for editable values.
- Show units next to values whenever space allows.
- Redraw only changed regions when possible to reduce flicker.
- Keep screen labels short, such as `Mode`, `Freq.`, and `PWM 0`.

## Open Questions

- Should each PWM channel have an independent frequency, or should all channels
  share one global frequency?
- Should pulse width be displayed in `ms`, `us`, or auto-scaled units?
- What are the minimum, maximum, and step sizes for duty cycle, pulse width, and
  frequency?
