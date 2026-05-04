#include <stdio.h>

#include "pico/multicore.h"
#include "pico/stdlib.h"
#include "pico/stdio_usb.h"

#include "display.h"
#include "encoder.h"

#define USB_CONNECT_TIMEOUT_MS 5000
#define TASK_SLEEP_MS 1000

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
    printf("Encoder bring-up: CLK=GP8 DT=GP9 SWITCH=GP10, internal pull-ups enabled\r\n");

    encoder_init();
    encoder_event_t encoder_event;

    while (true) {
        if (encoder_poll(&encoder_event)) {
            if (encoder_event.rotation_delta > 0) {
                printf("Encoder: clockwise, position=%ld\r\n", encoder_event.position);
            } else if (encoder_event.rotation_delta < 0) {
                printf("Encoder: counterclockwise, position=%ld\r\n", encoder_event.position);
            }

            if (encoder_event.switch_pressed_event) {
                printf("Encoder switch: pressed\r\n");
            }
            if (encoder_event.switch_released_event) {
                printf("Encoder switch: released\r\n");
            }
        }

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
