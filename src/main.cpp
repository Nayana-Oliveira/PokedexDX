#include <Arduino.h>
#include <lvgl.h>
#include <Arduino_GFX_Library.h>
#include "display.h"

void setup()
{
    Serial.begin(115200);

    display_init();

    lv_obj_t *label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "POKEDEX");

    lv_obj_center(label);
}

void loop()
{
    lv_timer_handler();
    delay(5);
}