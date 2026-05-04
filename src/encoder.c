#include "encoder.h"

#include "hardware/gpio.h"
#include "pico/stdlib.h"

#define ENCODER_CLK_PIN 8
#define ENCODER_DT_PIN 9
#define ENCODER_SWITCH_PIN 10

#define ENCODER_TRANSITIONS_PER_DETENT 2
#define SWITCH_DEBOUNCE_MS 25

static uint8_t previous_encoder_state;
static int8_t encoder_transition_accumulator;
static int32_t encoder_position;

static bool switch_raw_state;
static bool switch_debounced_state;
static uint32_t switch_last_change_ms;

static uint8_t encoder_read_state(void)
{
    const uint8_t clk = gpio_get(ENCODER_CLK_PIN) ? 1u : 0u;
    const uint8_t dt = gpio_get(ENCODER_DT_PIN) ? 1u : 0u;

    return (uint8_t)((clk << 1) | dt);
}

static bool switch_read_pressed(void)
{
    return !gpio_get(ENCODER_SWITCH_PIN);
}

void encoder_init(void)
{
    gpio_init(ENCODER_CLK_PIN);
    gpio_init(ENCODER_DT_PIN);
    gpio_init(ENCODER_SWITCH_PIN);

    gpio_set_dir(ENCODER_CLK_PIN, GPIO_IN);
    gpio_set_dir(ENCODER_DT_PIN, GPIO_IN);
    gpio_set_dir(ENCODER_SWITCH_PIN, GPIO_IN);

    gpio_pull_up(ENCODER_CLK_PIN);
    gpio_pull_up(ENCODER_DT_PIN);
    gpio_pull_up(ENCODER_SWITCH_PIN);

    previous_encoder_state = encoder_read_state();
    encoder_transition_accumulator = 0;
    encoder_position = 0;

    switch_raw_state = switch_read_pressed();
    switch_debounced_state = switch_raw_state;
    switch_last_change_ms = to_ms_since_boot(get_absolute_time());
}

bool encoder_poll(encoder_event_t *event)
{
    if (event == NULL) {
        return false;
    }

    event->position = encoder_position;
    event->rotation_delta = 0;
    event->switch_pressed = switch_debounced_state;
    event->switch_pressed_event = false;
    event->switch_released_event = false;

    static const int8_t transition_table[16] = {
        0, -1, 1, 0,
        1, 0, 0, -1,
        -1, 0, 0, 1,
        0, 1, -1, 0,
    };

    const uint8_t encoder_state = encoder_read_state();
    if (encoder_state != previous_encoder_state) {
        const uint8_t transition_index = (uint8_t)((previous_encoder_state << 2) | encoder_state);
        const int8_t transition_delta = transition_table[transition_index];

        if (transition_delta == 0) {
            encoder_transition_accumulator = 0;
        } else {
            encoder_transition_accumulator += transition_delta;

            if (encoder_transition_accumulator >= ENCODER_TRANSITIONS_PER_DETENT) {
                encoder_transition_accumulator = 0;
                encoder_position++;
                event->rotation_delta = 1;
            } else if (encoder_transition_accumulator <= -ENCODER_TRANSITIONS_PER_DETENT) {
                encoder_transition_accumulator = 0;
                encoder_position--;
                event->rotation_delta = -1;
            }
        }

        previous_encoder_state = encoder_state;
    }

    const uint32_t now_ms = to_ms_since_boot(get_absolute_time());
    const bool current_switch_raw_state = switch_read_pressed();

    if (current_switch_raw_state != switch_raw_state) {
        switch_raw_state = current_switch_raw_state;
        switch_last_change_ms = now_ms;
    }

    if (switch_raw_state != switch_debounced_state &&
            (uint32_t)(now_ms - switch_last_change_ms) >= SWITCH_DEBOUNCE_MS) {
        switch_debounced_state = switch_raw_state;
        event->switch_pressed = switch_debounced_state;
        event->switch_pressed_event = switch_debounced_state;
        event->switch_released_event = !switch_debounced_state;
    }

    event->position = encoder_position;

    return event->rotation_delta != 0 ||
        event->switch_pressed_event ||
        event->switch_released_event;
}
