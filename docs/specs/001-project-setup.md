# Project Setup

## Goal

Create the initial C firmware project setup for the RP2350-Zero, including the
build toolchain configuration and a minimal source file that proves multicore
startup and USB serial stdio are working.

This spec establishes the base project structure that later firmware features
will build on.

## Scope

### Included

- RP2350-Zero build configuration.
- Pico SDK based C project setup.
- Git repository initialization.
- A `main.c` hello-world style firmware entry point.
- USB serial configured as stdio output.
- Bare-metal multicore startup matching the strategy in `README.md`.

### Not Included

- PWM output behavior.
- Encoder input handling.
- Display rendering.
- Menu or UI state machine behavior.
- Persistent settings storage.

## Inputs

| Input | Source | Behavior |
| --- | --- | --- |
| Build command | Developer workstation | Compiles the firmware for the RP2350 target. |
| Device boot | RP2350-Zero reset or power-on | Starts the firmware and initializes stdio. |
| USB serial connection | Host computer | Receives startup messages from the device. |

## Outputs

| Output | Target | Behavior |
| --- | --- | --- |
| Firmware artifact | Build directory | Produces a loadable RP2350 firmware image. |
| Core 0 startup message | USB serial stdio | Reports that the peripherals/control task has started. |
| Core 1 startup message | USB serial stdio | Reports that the UI task has started. |

## State

| State | Description |
| --- | --- |
| Core 0 loop | Long-running peripherals/control loop placeholder. |
| Core 1 loop | Long-running UI loop placeholder. |

## Behavior

On boot, the firmware initializes USB serial stdio, starts the second RP2350
core, and enters one long-running loop per core.

Core 0 represents the future peripherals/control task. Core 1 represents the
future UI task. Each core prints a startup message over USB serial before
entering its loop.

The implementation must not introduce an RTOS or thread scheduler. Multicore
startup should use the RP2350/Pico SDK multicore support.

## Edge Cases

- If USB serial is not connected immediately at boot, the firmware should still
  continue running.
- Startup logging should not block either core permanently.
- Empty placeholder loops should avoid busy behavior that makes later hardware
  debugging difficult.

## Acceptance Criteria

- The project has a valid build configuration for the RP2350-Zero.
- The project can be built from a clean checkout using the documented build
  command.
- The workspace is initialized as a Git repository.
- The source tree contains `src/main.c`.
- `main.c` initializes USB serial stdio.
- `main.c` starts one task on core 0 and one task on core 1 using bare-metal
  multicore execution.
- The USB serial output includes a startup message for the UI task.
- The USB serial output includes a startup message for the peripherals/control
  task.
- Both cores enter long-running loops after startup.

## Implementation Notes

- Use the Pico SDK for RP2350 support.
- Follow the multicore strategy documented in `README.md`.
- Core 0 is reserved for peripherals/control behavior.
- Core 1 is reserved for UI behavior.
- Keep the initial firmware minimal; later specs should define PWM, encoder,
  display, and menu behavior.

## Related Files

| Path | Purpose |
| --- | --- |
| `README.md` | Contains the expected multicore strategy and hardware overview. |
| `src/main.c` | Initial firmware entry point. |

## Verification

- Confirm `git status` runs successfully from the project root.
- Build the project from a clean checkout.
- Flash the firmware onto the RP2350-Zero.
- Open the USB serial port from a host computer.
- Confirm the UI task startup message is printed.
- Confirm the peripherals/control task startup message is printed.

## Open Questions

- Which exact build command should be documented once the toolchain files are
  committed?
