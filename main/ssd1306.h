#ifndef _OLED_H
#define _OLED_H

#include <driver/i2c_master.h>

#define SSD1306_PORT 0x3C

typedef struct {
    i2c_master_dev_handle_t handle;
    uint8_t framebuffer[8][128];
    uint8_t width;
    uint8_t height;
} ssd1306_t;

void ssd1306_init(i2c_master_bus_handle_t master_handle, ssd1306_t *display, uint8_t width, uint8_t height);
void ssd1306_setpixel(ssd1306_t *display, uint8_t x, uint8_t y);
void ssd1306_display(ssd1306_t *display);
void ssd1306_line(ssd1306_t *display, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
void ssd1306_func(ssd1306_t *display, float (*func)(float x));

#endif
