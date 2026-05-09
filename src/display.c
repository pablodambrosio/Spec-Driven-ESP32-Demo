#include "display.h"

#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"
#include "u8g2.h"

#define DISPLAY_I2C i2c0
#define DISPLAY_I2C_BAUDRATE_HZ 400000
#define DISPLAY_SDA_PIN 0
#define DISPLAY_SCL_PIN 1
#define DISPLAY_ADDR 0x3C
#define DISPLAY_I2C_WRITE_TIMEOUT_US 20000

static uint8_t display_transfer_buffer[32];
static uint8_t display_transfer_len;
static bool display_i2c_ok;

static uint8_t display_u8g2_byte_i2c(
    u8x8_t *u8x8,
    uint8_t msg,
    uint8_t arg_int,
    void *arg_ptr)
{
    switch (msg) {
    case U8X8_MSG_BYTE_INIT:
        i2c_init(DISPLAY_I2C, DISPLAY_I2C_BAUDRATE_HZ);
        gpio_set_function(DISPLAY_SDA_PIN, GPIO_FUNC_I2C);
        gpio_set_function(DISPLAY_SCL_PIN, GPIO_FUNC_I2C);
        gpio_pull_up(DISPLAY_SDA_PIN);
        gpio_pull_up(DISPLAY_SCL_PIN);
        display_i2c_ok = true;
        break;

    case U8X8_MSG_BYTE_START_TRANSFER:
        display_transfer_len = 0;
        break;

    case U8X8_MSG_BYTE_SEND: {
        const uint8_t *data = (const uint8_t *)arg_ptr;

        while (arg_int > 0) {
            const uint8_t space =
                (uint8_t)(sizeof(display_transfer_buffer) - display_transfer_len);
            const uint8_t chunk = arg_int < space ? arg_int : space;

            for (uint8_t i = 0; i < chunk; i++) {
                display_transfer_buffer[display_transfer_len + i] = data[i];
            }

            display_transfer_len = (uint8_t)(display_transfer_len + chunk);
            data += chunk;
            arg_int = (uint8_t)(arg_int - chunk);

            if (display_transfer_len == sizeof(display_transfer_buffer) && arg_int > 0) {
                const int written = i2c_write_timeout_us(
                    DISPLAY_I2C,
                    u8x8_GetI2CAddress(u8x8) >> 1,
                    display_transfer_buffer,
                    display_transfer_len,
                    false,
                    DISPLAY_I2C_WRITE_TIMEOUT_US);

                if (written != display_transfer_len) {
                    display_i2c_ok = false;
                    return 0;
                }

                display_transfer_len = 0;
            }
        }
        break;
    }

    case U8X8_MSG_BYTE_END_TRANSFER:
        if (display_transfer_len > 0) {
            const int written = i2c_write_timeout_us(
                DISPLAY_I2C,
                u8x8_GetI2CAddress(u8x8) >> 1,
                display_transfer_buffer,
                display_transfer_len,
                false,
                DISPLAY_I2C_WRITE_TIMEOUT_US);

            if (written != display_transfer_len) {
                display_i2c_ok = false;
                return 0;
            }
        }
        break;

    default:
        return 0;
    }

    return 1;
}

static uint8_t display_u8g2_gpio_and_delay(
    u8x8_t *u8x8,
    uint8_t msg,
    uint8_t arg_int,
    void *arg_ptr)
{
    (void)u8x8;
    (void)arg_ptr;

    switch (msg) {
    case U8X8_MSG_GPIO_AND_DELAY_INIT:
        break;

    case U8X8_MSG_DELAY_NANO:
    case U8X8_MSG_DELAY_100NANO:
        sleep_us(1);
        break;

    case U8X8_MSG_DELAY_10MICRO:
        sleep_us((uint32_t)arg_int * 10u);
        break;

    case U8X8_MSG_DELAY_MILLI:
        sleep_ms(arg_int);
        break;

    default:
        u8x8_SetGPIOResult(u8x8, 1);
        break;
    }

    return 1;
}

static void display_draw_bringup_page(u8g2_t *u8g2)
{
    u8g2_SetFontMode(u8g2, 1);
    u8g2_SetDrawColor(u8g2, 1);

    u8g2_SetFont(u8g2, u8g2_font_5x7_tr);
    u8g2_DrawStr(u8g2, 0, 7, "U8g2 integrated");
    u8g2_DrawHLine(u8g2, 0, 10, 128);

    u8g2_SetFont(u8g2, u8g2_font_6x12_tr);
    u8g2_DrawStr(u8g2, 0, 25, "SSD1306 128x64");
    u8g2_DrawStr(u8g2, 0, 39, "I2C GP0/GP1");

    u8g2_SetFont(u8g2, u8g2_font_logisoso16_tr);
    u8g2_DrawStr(u8g2, 80, 60, "ACK");

    u8g2_DrawFrame(u8g2, 0, 47, 68, 12);
    u8g2_DrawBox(u8g2, 2, 49, 42, 8);
}

bool display_bringup_run(void)
{
    u8g2_t u8g2;
    display_i2c_ok = true;

    u8g2_Setup_ssd1306_i2c_128x64_noname_1(
        &u8g2,
        U8G2_R0,
        display_u8g2_byte_i2c,
        display_u8g2_gpio_and_delay);
    u8x8_SetI2CAddress(&u8g2.u8x8, DISPLAY_ADDR << 1);

    u8g2_InitDisplay(&u8g2);
    u8g2_SetPowerSave(&u8g2, 0);
    u8g2_ClearDisplay(&u8g2);

    u8g2_FirstPage(&u8g2);
    do {
        display_draw_bringup_page(&u8g2);
    } while (u8g2_NextPage(&u8g2));

    return display_i2c_ok;
}
