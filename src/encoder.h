#ifndef PWM_DRIVER_ENCODER_H
#define PWM_DRIVER_ENCODER_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int8_t direction;
    int8_t step;
    bool fast;
    int32_t position;
} encoder_scroll_event_t;

typedef enum {
    ENCODER_PRESS_SHORT,
    ENCODER_PRESS_LONG,
} encoder_press_type_t;

typedef void (*encoder_scroll_callback_t)(const encoder_scroll_event_t *event, void *context);
typedef void (*encoder_button_callback_t)(void *context);
typedef void (*encoder_button_release_callback_t)(encoder_press_type_t press_type, void *context);

typedef struct {
    encoder_scroll_callback_t on_scroll;
    encoder_button_callback_t on_press;
    encoder_button_release_callback_t on_release;
    encoder_button_callback_t on_short_press;
    encoder_button_callback_t on_long_press;
    void *context;
} encoder_event_t;

void encoder_init(const encoder_event_t *callbacks);
void encoder_poll(void);

#endif
