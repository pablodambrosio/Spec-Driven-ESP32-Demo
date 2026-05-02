# Vanilla Spec-Driven Development

## Purpose

This document defines a lightweight spec-driven development workflow for this
firmware project. The goal is to describe behavior clearly before implementation
without adding heavy process or tooling.

Use this approach when adding firmware features, UI behavior, hardware support,
or any change where the expected behavior should be agreed before writing code.

## Workflow

### 1. Define the Goal

Start with a short description of the feature or change. The goal should explain
what problem is being solved and what the user or device should be able to do.

### 2. Describe the Behavior

Write the expected behavior in plain language. Include inputs, outputs, state
changes, limits, and error cases where relevant.

### 3. Define Acceptance Criteria

List the conditions that must be true for the feature to be considered complete.
Acceptance criteria should be concrete enough to test manually or with automated
tests.

### 4. Identify Dependencies

Document related hardware, firmware modules, libraries, timing constraints, and
configuration values.

### 5. Implement Against the Spec

Write the code to satisfy the documented behavior. If implementation reveals
that the spec is incomplete or incorrect, update the spec before or alongside
the code change.

### 6. Verify

Verify the implementation against the acceptance criteria. Record any known
limitations or open questions that remain.

## Spec Checklist

A good project spec should answer:

- What is being built?
- Why is it needed?
- Which inputs affect it?
- Which outputs or state changes should happen?
- What limits or constraints apply?
- How will completion be verified?
- What remains unresolved?

## Spec File Conventions

Spec-driven development files should live in `docs/specs/`. Each spec file
should have a stable numeric ID and a clear, dash-separated lowercase name.

Recommended naming format:

```text
docs/specs/<id>-<feature-name>.md
```

Examples:

| Spec | File name |
| --- | --- |
| Spec index | `docs/specs/000-spec-index.md` |
| User interface behavior | `docs/specs/001-user-interface.md` |
| PWM output behavior | `docs/specs/002-pwm-output.md` |
| Encoder input handling | `docs/specs/003-encoder-input.md` |
| Display rendering | `docs/specs/004-display-rendering.md` |
| Settings storage | `docs/specs/005-settings-storage.md` |

Naming rules:

- Use a 3-digit numeric ID at the start of each spec file.
- Use lowercase file names.
- Use `-` between words.
- Use `.md` for all specs.
- Name the file after the feature or behavior being specified.
- Avoid generic names such as `notes.md`, `new.md`, or `feature.md`.
- Keep one main feature or behavior per spec file.
- Do not reuse an ID after a spec has been created.

Recommended spec layout:

```text
|-- docs/
|   |-- spec-driven-development.md
|   |-- specs/
|   |   |-- 000-spec-index.md
|   |   |-- 001-user-interface.md
|   |   |-- 002-pwm-output.md
|   |   |-- 003-encoder-input.md
|   |   `-- 004-display-rendering.md
|   `-- imgs/
```

## Spec Index

Track all specs in `docs/specs/000-spec-index.md`. The index provides one place
to see what is planned, active, implemented, and verified.

Index template:

```md
# Spec Index

| ID | Spec | Status | Notes |
| --- | --- | --- | --- |
| 001 | [User Interface](001-user-interface.md) | NOT STARTED | Main OLED and encoder behavior |
| 002 | [PWM Output](002-pwm-output.md) | NOT STARTED | PWM generation and limits |
| 003 | [Encoder Input](003-encoder-input.md) | NOT STARTED | Rotation, button, and debounce behavior |
```

Status values:

| Status | Meaning |
| --- | --- |
| NOT STARTED | The spec or implementation has not started yet |
| PARTIAL | The spec or implementation has started but is not verified complete |
| COMPLETED | The implementation has been checked against the acceptance criteria |

## Template

Copy the structure below when creating a new feature spec.

```md
# Feature Name

## Status

Status: NOT STARTED

## Goal

Describe the feature in one or two short paragraphs.

## Scope

### Included

- Item that is part of this feature
- Another included behavior

### Not Included

- Item intentionally left out
- Future behavior not covered by this spec

## Inputs

| Input | Source | Behavior |
| --- | --- | --- |
| Example input | Encoder / button / firmware event | What this input does |

## Outputs

| Output | Target | Behavior |
| --- | --- | --- |
| Example output | Display / PWM / state | What should change |

## State

| State | Description |
| --- | --- |
| Example state | What the firmware must track |

## Behavior

Describe the expected behavior in normal operation.

## Edge Cases

- Edge case or boundary condition
- Error condition or invalid input

## Acceptance Criteria

- The feature does the expected thing under normal conditions.
- Boundary values are handled correctly.
- Invalid or unexpected inputs do not put the device into an unsafe state.

## Implementation Notes

- Relevant module, file, timer, pin, or peripheral note
- Constraint that matters during implementation

## Related Files

| Path | Purpose |
| --- | --- |
| `docs/example.md` | Related documentation or spec |
| `docs/imgs/example.png` | Related image or mockup |
| `src/example.c` | Related implementation file |

## Verification

- Manual test or automated test to run
- Hardware check to perform

## Open Questions

- Question that must be answered later
```

## Usage Notes

- Keep specs short unless the feature is complex.
- Prefer concrete values over vague descriptions.
- Update the spec when behavior changes.
- Keep open questions visible until they are resolved.
- Use only `NOT STARTED`, `PARTIAL`, or `COMPLETED` for spec status.
