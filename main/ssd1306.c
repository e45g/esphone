#include <driver/i2c_master.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "ssd1306.h"

void ssd1306_init(i2c_master_bus_handle_t master_handle, ssd1306_t *display, uint8_t width, uint8_t height) {
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SSD1306_PORT,
        .scl_speed_hz = 100000,
    };

    i2c_master_dev_handle_t dev_handle;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(master_handle, &dev_cfg, &dev_handle));

    uint8_t cmds[] = {
        0xAE,        // display off
        0xD5, 0x80,  // set clck divider
        0x81, 0x50,  // set contrast - brightness (0x00-0xFF)
        0xA8, 0x3F,  // set mux ratio to 64
        0xD3, 0x00,  // set offset to 0
        0x40,        // set start line to 0
        0x8D, 0x14,  // enable charge pump
        0x20, 0x00,  // horizontal addressing mode
        0xA1,        // set normal rotation (0xA1 to flip horizontally)
        0xC8,        // set normal rotation (0xC1 to flip vertically)
        0xDA, 0x12,  // COM pins - idk but its got to do something with rotation and this is the "default" value so I put it put it here just to make sure
        0xD9, 0x22,  // pre-charge period
        0xDB, 0x30,  // Vcomh deselect level
        0xAF         // display on

    };
    for(int i = 0; i < sizeof(cmds); i++) {
        uint8_t cmd[] = {0x00, cmds[i]};
        ESP_ERROR_CHECK(i2c_master_transmit(dev_handle, cmd, 2, -1));
    }

    display->handle = dev_handle;
    display->width = width;
    display->height = height;
}

void ssd1306_display(ssd1306_t *display) {
    uint8_t set_page[] = {0x00, 0x22, 0x00, 0x07};
    ESP_ERROR_CHECK(i2c_master_transmit(display->handle, set_page, 4, -1));

    uint8_t set_pos[] = {0x00, 0x21, 0x00, display->width-1};
    ESP_ERROR_CHECK(i2c_master_transmit(display->handle, set_pos, 4, -1));

    for (int i = 0; i < 8; i++) {
        uint8_t data[129] = {0x40};
        memcpy(&data[1], display->framebuffer[i], 128);
        ESP_ERROR_CHECK(i2c_master_transmit(display->handle, data, 129, -1));
    }
}

void ssd1306_setpixel(ssd1306_t *display, uint8_t x, uint8_t y) {
    if (x >= display->width || y >= display->height) return;
    uint8_t page = y / 8;
    display->framebuffer[page][x] |= 1 << (y % 8);
}

void ssd1306_line(ssd1306_t *display, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;

    while (1) {
        ssd1306_setpixel(display, x1, y1);
        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
}


// left side = -display->width/2
// right side = display->width/2

void ssd1306_func(ssd1306_t *display, float (*func)(float x)) {
    float s = 5;
    float st = 0.1;
    for (float i = -display->width/s/2; i < display->width/s/2; i += st) {
        float x = i;
        float y = func(x);

        int px1 = display->width/2 + x * s;
        int py1 = display->height/2 - y * s;

        float x2 = i+st;
        float y2 = func(x2);

        int px2 = display->width/2 + x2 * s;
        int py2 = display->height/2 - y2 * s;

        ssd1306_line(display, px1, py1, px2, py2);
    }
}

