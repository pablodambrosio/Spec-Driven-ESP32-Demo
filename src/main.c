#include <stdio.h>

#include "pico/multicore.h"
#include "pico/stdlib.h"
#include "pico/stdio_usb.h"

#include "display.h"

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
        printf("Core 1: UI task running\r\n");
        sleep_ms(TASK_SLEEP_MS);
    }
}

static void peripherals_task(void)
{
    printf("Core 0: Peripherals/control task started\r\n");

    while (true) {
        printf("Core 0: Peripherals/control task running\r\n");
        sleep_ms(TASK_SLEEP_MS);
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
