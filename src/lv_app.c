#include "lv_app.h"

// 全局变量声明
static lv_obj_t *label_adc1;
static lv_obj_t *label_adc2;
static lv_obj_t *label_adc1_title;
static lv_obj_t *label_adc2_title;
static lv_obj_t *chart;  // 可选：添加图表显示

const lv_font_t lv_font_montserrat_20;
const lv_font_t lv_font_montserrat_24;


// 可选：创建ADC值变化图表
static void create_adc_chart(void) {
    // 创建图表对象
    chart = lv_chart_create(lv_scr_act());
    lv_obj_set_size(chart, 200, 150);
    lv_obj_align(chart, LV_ALIGN_TOP_RIGHT, -20, 40);
    lv_chart_set_type(chart, LV_CHART_TYPE_LINE);
    lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, 0, 3300);  // 0-3.3V
    lv_chart_set_point_count(chart, 50);
    lv_chart_set_div_line_count(chart, 10, 5);
    
    // 添加ADC1数据序列
    lv_chart_series_t *ser1 = lv_chart_add_series(chart, lv_color_hex(0xFF0000), LV_CHART_AXIS_PRIMARY_Y);
    // 添加ADC2数据序列
    lv_chart_series_t *ser2 = lv_chart_add_series(chart, lv_color_hex(0x00FF00), LV_CHART_AXIS_PRIMARY_Y);
    
    // 图表标题
    lv_obj_t *chart_title = lv_label_create(lv_scr_act());
    lv_label_set_text(chart_title, "ADC Waveform");
    lv_obj_align_to(chart_title, chart, LV_ALIGN_OUT_TOP_MID, 0, -10);
}


void create_adc_labels(void) {
    // 创建标题样式
    // static lv_style_t title_style;
    // lv_style_init(&title_style);
    // lv_style_set_text_font(&title_style, &lv_font_montserrat_20);
    // lv_style_set_text_color(&title_style, lv_color_hex(0xFFFFFF));
    
    // // 创建数值样式
    // static lv_style_t value_style;
    // lv_style_init(&value_style);
    // lv_style_set_text_font(&value_style, &lv_font_montserrat_24);
    // lv_style_set_text_color(&value_style, lv_color_hex(0x00FF00));
    // lv_style_set_bg_color(&value_style, lv_color_hex(0x222222));
    // lv_style_set_bg_opa(&value_style, LV_OPA_50);
    // lv_style_set_pad_all(&value_style, 10);
    // lv_style_set_radius(&value_style, 5);
    // lv_style_set_border_width(&value_style, 2);
    // lv_style_set_border_color(&value_style, lv_color_hex(0x444444));

    // 创建ADC1标题
    label_adc1_title = lv_label_create(lv_scr_act());
    lv_label_set_text(label_adc1_title, "Channel 1:");
    //lv_obj_add_style(label_adc1_title, &title_style, 0);
    lv_obj_align(label_adc1_title, LV_ALIGN_TOP_LEFT, 20, 40);

    // 创建ADC1数值显示
    label_adc1 = lv_label_create(lv_scr_act());
    lv_label_set_text(label_adc1, "0.000 V");
    //lv_obj_add_style(label_adc1, &value_style, 0);
    lv_obj_set_size(label_adc1, 150, 50);
    lv_obj_align_to(label_adc1, label_adc1_title, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 10);

    // 创建ADC2标题
    label_adc2_title = lv_label_create(lv_scr_act());
    lv_label_set_text(label_adc2_title, "Channel 2:");
    //lv_obj_add_style(label_adc2_title, &title_style, 0);
    lv_obj_align(label_adc2_title, LV_ALIGN_TOP_LEFT, 20, 150);

    // 创建ADC2数值显示
    label_adc2 = lv_label_create(lv_scr_act());
    lv_label_set_text(label_adc2, "0.000 V");
    //lv_obj_add_style(label_adc2, &value_style, 0);
    lv_obj_set_size(label_adc2, 150, 50);
    lv_obj_align_to(label_adc2, label_adc2_title, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 10);
    
    // 可选：创建图表显示
    //create_adc_chart();
}

static char adc1_str[30], adc2_str[30];

void update_adc_with_filter(float fadc1, float fadc2) {

    snprintf(adc1_str, sizeof(adc1_str), 
            "ADC1: %.3f V\n", fadc1);
    lv_label_set_text(label_adc1, adc1_str);
    
    
    snprintf(adc2_str, sizeof(adc2_str), 
            "VCOREA: %.3f V\n",fadc2);
    lv_label_set_text(label_adc2, adc2_str);

}
