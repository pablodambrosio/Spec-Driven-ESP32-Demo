#include <stdio.h>

#include "pico/multicore.h"
#include "pico/stdlib.h"
#include "pico/stdio_usb.h"

#include "display.h"
#include "encoder.h"

#define USB_CONNECT_TIMEOUT_MS 5000
#define TASK_SLEEP_MS 1000

int32_t position = 0;

static void handle_encoder_scroll(const encoder_scroll_event_t *event, void *context)
{
    (void)context;

    const char *direction = event->direction > 0 ? "up" : "down";
    const char *speed = event->fast ? "fast" : "normal";

    position += event->direction * event->step;

    printf("Encoder scroll: %s, speed=%s, step=%d, position=%ld\r\n",
        direction,
        speed,
        event->step,
        position);

}

static void handle_encoder_press(void *context)
{
    (void)context;
    printf("Encoder switch: pressed\r\n");
}

static void handle_encoder_release(encoder_press_type_t press_type, void *context)
{
    (void)context;

    const char *press_name =
        press_type == ENCODER_PRESS_LONG ? "long" : "short";

    printf("Encoder switch: released, press=%s\r\n", press_name);
}

static void handle_encoder_short_press(void *context)
{
    (void)context;
    printf("Encoder switch: short press\r\n");
}

static void handle_encoder_long_press(void *context)
{
    (void)context;
    printf("Encoder switch: long press\r\n");
}

static void wait_for_usb_stdio(void)
{
    const absolute_time_t timeout = make_timeout_time_ms(USB_CONNECT_TIMEOUT_MS);

    while (!stdio_usb_connected() && !time_reached(timeout)) {
        sleep_ms(100);
    }
}

static void ui_task(void)
{
    printf("Core 1: UI task started\r\n");

    if (display_bringup_run()) {
        printf("Display bring-up: SSD1306 initialized and test pattern rendered\r\n");
    } else {
        printf("Display bring-up: failed; continuing without display\r\n");
    }

    while (true) {
        sleep_ms(TASK_SLEEP_MS);
    }
}

static void peripherals_task(void)
{
    printf("Core 0: Peripherals/control task started\r\n");
    printf("Encoder input: CLK=GP8 DT=GP9 SWITCH=GP10, short/long press and fast scroll enabled\r\n");

    const encoder_event_t encoder_callbacks = {
        .on_scroll = handle_encoder_scroll,
        .on_press = handle_encoder_press,
        .on_release = handle_encoder_release,
        .on_short_press = handle_encoder_short_press,
        .on_long_press = handle_encoder_long_press,
        .context = NULL,
    };

    encoder_init(&encoder_callbacks);

    while (true) {
        encoder_poll();
        sleep_ms(1);
    }
}

int main(void)
{
    stdio_init_all();
    wait_for_usb_stdio();

    printf("Core 0: Main task started\r\n");

    multicore_launch_core1(ui_task);
    peripherals_task();

    return 0;
}
