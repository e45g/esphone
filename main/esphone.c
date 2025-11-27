#include <hal/i2c_types.h>
#include <driver/i2c_master.h>
#include <driver/i2c_slave.h>
#include <math.h>

#include "ssd1306.h"

#define SCL_PIN 22
#define SDA_PIN 21

void i2c_master_init(i2c_master_bus_handle_t *bus_handle) {
    i2c_master_bus_config_t conf = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_NUM_0,
        .scl_io_num = SCL_PIN,
        .sda_io_num = SDA_PIN,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&conf, bus_handle));
}

float fn1(float x) {
    return cos(x) + 2;
}

void app_main(void)
{
    i2c_master_bus_handle_t master_handle;
    i2c_master_init(&master_handle);

    ssd1306_t display = {0};
    ssd1306_init(master_handle, &display, 128, 64);

    ssd1306_line(&display, 0, display.height/2, display.width-1, display.height/2);
    ssd1306_line(&display, display.width/2, 0, display.width/2, display.height-1);

    ssd1306_func(&display, fn1);

    ssd1306_display(&display);
}
