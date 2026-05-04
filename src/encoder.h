#ifndef PWM_DRIVER_ENCODER_H
#define PWM_DRIVER_ENCODER_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t position;
    int8_t rotation_delta;
    bool switch_pressed;
    bool switch_pressed_event;
    bool switch_released_event;
} encoder_event_t;

void encoder_init(void);
bool encoder_poll(encoder_event_t *event);

#endif
