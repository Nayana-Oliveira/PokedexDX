#include "display.h"
#include "config.h"

#include <Arduino_GFX_Library.h>
#include <lvgl.h>

Arduino_DataBus *bus = new Arduino_ESP32SPI(
    TFT_DC,
    TFT_CS,
    TFT_SCLK,
    TFT_MOSI,
    TFT_MISO
);

Arduino_GFX *gfx = new Arduino_ILI9341(
    bus,
    TFT_RST,
    0,
    false
);

static lv_color_t buf[SCREEN_WIDTH * 10];

static void my_disp_flush(lv_display_t *display,
                          const lv_area_t *area,
                          uint8_t *px_map)
{
    uint32_t w = area->x2 - area->x1 + 1;
    uint32_t h = area->y2 - area->y1 + 1;

    gfx->draw16bitRGBBitmap(
    area->x1,
    area->y1,
    (uint16_t *)px_map,
    w,
    h);

    lv_display_flush_ready(display);
}

void display_init()
{
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    gfx->begin();
    gfx->setRotation(0);

    gfx->fillScreen(BLACK);

    lv_init();

    gfx->setRotation(0);

lv_display_t *disp = lv_display_create(
    SCREEN_WIDTH,
    SCREEN_HEIGHT
);

    lv_display_set_buffers(
        disp,
        buf,
        NULL,
        sizeof(buf),
        LV_DISPLAY_RENDER_MODE_PARTIAL
    );

    lv_display_set_flush_cb(
        disp,
        my_disp_flush
    );
}