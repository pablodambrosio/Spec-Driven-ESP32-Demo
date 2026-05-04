#include "display.h"

#include <string.h>

#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"

#define DISPLAY_I2C i2c0
#define DISPLAY_I2C_BAUDRATE_HZ 400000
#define DISPLAY_SDA_PIN 0
#define DISPLAY_SCL_PIN 1
#define DISPLAY_ADDR 0x3C
#define DISPLAY_I2C_WRITE_TIMEOUT_US 20000

#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64
#define DISPLAY_PAGE_HEIGHT 8
#define DISPLAY_PAGE_COUNT (DISPLAY_HEIGHT / DISPLAY_PAGE_HEIGHT)
#define DISPLAY_BUFFER_SIZE (DISPLAY_WIDTH * DISPLAY_PAGE_COUNT)
#define DISPLAY_DATA_CHUNK_SIZE 16

static uint8_t display_buffer[DISPLAY_BUFFER_SIZE];

static bool display_write(const uint8_t *data, size_t len)
{
    const int written = i2c_write_timeout_us(
        DISPLAY_I2C,
        DISPLAY_ADDR,
        data,
        len,
        false,
        DISPLAY_I2C_WRITE_TIMEOUT_US);
    return written == (int)len;
}

static bool display_command(uint8_t command)
{
    const uint8_t packet[] = {0x00, command};
    return display_write(packet, sizeof(packet));
}

static bool display_commands(const uint8_t *commands, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        if (!display_command(commands[i])) {
            return false;
        }
    }

    return true;
}

static void display_set_pixel(int x, int y, bool on)
{
    if (x < 0 || x >= DISPLAY_WIDTH || y < 0 || y >= DISPLAY_HEIGHT) {
        return;
    }

    const size_t index = (size_t)x + ((size_t)y / DISPLAY_PAGE_HEIGHT) * DISPLAY_WIDTH;
    const uint8_t bit = (uint8_t)(1u << (y % DISPLAY_PAGE_HEIGHT));

    if (on) {
        display_buffer[index] |= bit;
    } else {
        display_buffer[index] &= (uint8_t)~bit;
    }
}

static void display_draw_line(int x0, int y0, int x1, int y1)
{
    int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int sx = x0 < x1 ? 1 : -1;
    int dy = y1 > y0 ? y0 - y1 : y1 - y0;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;

    while (true) {
        display_set_pixel(x0, y0, true);

        if (x0 == x1 && y0 == y1) {
            break;
        }

        const int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

static void display_draw_test_pattern(void)
{
    memset(display_buffer, 0, sizeof(display_buffer));

    for (int x = 0; x < DISPLAY_WIDTH; x++) {
        display_set_pixel(x, 0, true);
        display_set_pixel(x, DISPLAY_HEIGHT - 1, true);
    }

    for (int y = 0; y < DISPLAY_HEIGHT; y++) {
        display_set_pixel(0, y, true);
        display_set_pixel(DISPLAY_WIDTH - 1, y, true);
    }

    display_draw_line(4, 4, DISPLAY_WIDTH - 5, DISPLAY_HEIGHT - 5);
    display_draw_line(DISPLAY_WIDTH - 5, 4, 4, DISPLAY_HEIGHT - 5);

    for (int y = 48; y < 56; y++) {
        for (int x = 10; x < 118; x++) {
            const bool on = ((x / 6) % 2) == 0;
            display_set_pixel(x, y, on);
        }
    }
}

static bool display_flush(void)
{
    if (!display_command(0x21) || !display_command(0) || !display_command(DISPLAY_WIDTH - 1)) {
        return false;
    }
    if (!display_command(0x22) || !display_command(0) || !display_command(DISPLAY_PAGE_COUNT - 1)) {
        return false;
    }

    uint8_t packet[DISPLAY_DATA_CHUNK_SIZE + 1];
    packet[0] = 0x40;

    for (size_t offset = 0; offset < DISPLAY_BUFFER_SIZE; offset += DISPLAY_DATA_CHUNK_SIZE) {
        size_t chunk_len = DISPLAY_DATA_CHUNK_SIZE;
        if (offset + chunk_len > DISPLAY_BUFFER_SIZE) {
            chunk_len = DISPLAY_BUFFER_SIZE - offset;
        }

        memcpy(&packet[1], &display_buffer[offset], chunk_len);
        if (!display_write(packet, chunk_len + 1)) {
            return false;
        }
    }

    return true;
}

bool display_bringup_run(void)
{
    i2c_init(DISPLAY_I2C, DISPLAY_I2C_BAUDRATE_HZ);
    gpio_set_function(DISPLAY_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(DISPLAY_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(DISPLAY_SDA_PIN);
    gpio_pull_up(DISPLAY_SCL_PIN);

    sleep_ms(100);

    static const uint8_t init_sequence[] = {
        0xAE,       // Display off
        0xD5, 0x80, // Default display clock
        0xA8, 0x3F, // 64-pixel multiplex
        0xD3, 0x00, // No display offset
        0x40,       // Display starts at line 0
        0x8D, 0x14, // Enable charge pump
        0x20, 0x00, // Horizontal addressing mode
        0xA1,       // Segment remap
        0xC8,       // COM output scan direction remap
        0xDA, 0x12, // COM pins for 128x64 display
        0x81, 0xCF, // Contrast
        0xD9, 0xF1, // Pre-charge period
        0xDB, 0x40, // VCOMH deselect level
        0xA4,       // Resume RAM content display
        0xA6,       // Normal display
        0x2E,       // Deactivate scroll
        0xAF,       // Display on
    };

    if (!display_commands(init_sequence, sizeof(init_sequence))) {
        return false;
    }

    memset(display_buffer, 0, sizeof(display_buffer));
    if (!display_flush()) {
        return false;
    }

    sleep_ms(100);
    display_draw_test_pattern();
    return display_flush();
}
