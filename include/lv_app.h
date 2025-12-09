#ifndef LV_APP_H
#define LV_APP_H

#include "lv_port_disp.h"
#include "lv_conf.h"
#include "lvgl.h"

void create_adc_labels(void);
void update_adc_with_filter(float fadc1, float fadc2);

#endif