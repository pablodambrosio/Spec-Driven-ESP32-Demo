#include "encoder.h"

#include "hardware/gpio.h"
#include "pico/stdlib.h"

#define ENCODER_CLK_PIN 8
#define ENCODER_DT_PIN 9
#define ENCODER_SWITCH_PIN 10

#define ENCODER_TRANSITIONS_PER_DETENT 2
#define SWITCH_DEBOUNCE_MS 25
#define SWITCH_LONG_PRESS_MS 700
#define ENCODER_FAST_SCROLL_MS 10
#define ENCODER_NORMAL_SCROLL_STEP 1
#define ENCODER_FAST_SCROLL_STEP 10

static encoder_event_t encoder_callbacks;
static uint8_t previous_encoder_state;
static int8_t encoder_transition_accumulator;
static int32_t encoder_position;
static uint32_t last_scroll_ms;
static bool has_scroll_time;

static bool switch_raw_state;
static bool switch_debounced_state;
static uint32_t switch_last_change_ms;
static uint32_t switch_press_ms;
static bool switch_long_press_reported;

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

static void encoder_report_scroll(int8_t direction, uint32_t now_ms)
{
    encoder_position += direction;

    const uint32_t elapsed_ms = now_ms - last_scroll_ms;
    const bool fast = has_scroll_time && elapsed_ms <= ENCODER_FAST_SCROLL_MS;

    has_scroll_time = true;
    last_scroll_ms = now_ms;

    if (encoder_callbacks.on_scroll != NULL) {
        const encoder_scroll_event_t event = {
            .direction = direction,
            .step = fast ? ENCODER_FAST_SCROLL_STEP : ENCODER_NORMAL_SCROLL_STEP,
            .fast = fast,
            .position = encoder_position,
        };

        encoder_callbacks.on_scroll(&event, encoder_callbacks.context);
    }
}

void encoder_init(const encoder_event_t *callbacks)
{
    if (callbacks != NULL) {
        encoder_callbacks = *callbacks;
    } else {
        encoder_callbacks = (encoder_event_t){0};
    }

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
    last_scroll_ms = 0;
    has_scroll_time = false;

    switch_raw_state = switch_read_pressed();
    switch_debounced_state = switch_raw_state;
    switch_last_change_ms = to_ms_since_boot(get_absolute_time());
    switch_press_ms = switch_debounced_state ? switch_last_change_ms : 0;
    switch_long_press_reported = false;
}

void encoder_poll(void)
{
    const uint32_t now_ms = to_ms_since_boot(get_absolute_time());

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
                encoder_report_scroll(1, now_ms);
            } else if (encoder_transition_accumulator <= -ENCODER_TRANSITIONS_PER_DETENT) {
                encoder_transition_accumulator = 0;
                encoder_report_scroll(-1, now_ms);
            }
        }

        previous_encoder_state = encoder_state;
    }

    const bool current_switch_raw_state = switch_read_pressed();

    if (current_switch_raw_state != switch_raw_state) {
        switch_raw_state = current_switch_raw_state;
        switch_last_change_ms = now_ms;
    }

    if (switch_raw_state != switch_debounced_state &&
            (uint32_t)(now_ms - switch_last_change_ms) >= SWITCH_DEBOUNCE_MS) {
        switch_debounced_state = switch_raw_state;

        if (switch_debounced_state) {
            switch_press_ms = now_ms;
            switch_long_press_reported = false;

            if (encoder_callbacks.on_press != NULL) {
                encoder_callbacks.on_press(encoder_callbacks.context);
            }
        } else {
            const bool was_long_press = switch_long_press_reported ||
                (uint32_t)(now_ms - switch_press_ms) >= SWITCH_LONG_PRESS_MS;
            const encoder_press_type_t press_type =
                was_long_press ? ENCODER_PRESS_LONG : ENCODER_PRESS_SHORT;

            if (encoder_callbacks.on_release != NULL) {
                encoder_callbacks.on_release(press_type, encoder_callbacks.context);
            }
            if (!was_long_press && encoder_callbacks.on_short_press != NULL) {
                encoder_callbacks.on_short_press(encoder_callbacks.context);
            }
        }
    }

    if (switch_debounced_state &&
            !switch_long_press_reported &&
            (uint32_t)(now_ms - switch_press_ms) >= SWITCH_LONG_PRESS_MS) {
        switch_long_press_reported = true;

        if (encoder_callbacks.on_long_press != NULL) {
            encoder_callbacks.on_long_press(encoder_callbacks.context);
        }
    }
}
