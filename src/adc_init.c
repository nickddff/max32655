#include <mxc.h>
#include "adc_init.h"
#include "adc.h" 
#include "lv_app.h"

static int32_t adc_val = 0;
static int32_t internal_vol = 0;
uint8_t overflow;

int init_adc_channels(void)
{
    if (MXC_ADC_Init() != E_NO_ERROR) {
        printf("ADC Initialization Failed\n");
        return -1;
    }
   
    MXC_ADC_SetMonitorChannel(MXC_ADC_MONITOR_0, MXC_ADC_CH_0);
    MXC_ADC_EnableMonitor(MXC_ADC_MONITOR_0);
}

void adc_read_handle(void)
{
    static double fvalue, fvol;
    MXC_ADC_SetExtScale(MXC_ADC_SCALE_2);
    adc_val = MXC_ADC_StartConversion(MXC_ADC_CH_0);
    overflow = (adc_val == E_OVERFLOW ? 1 : 0);
    //printf("0: 0x%04x%s\n", adc_val, overflow? "*":" ");

    fvalue = (2.44 / 0x3FF) * adc_val;
    printf("val: %0.3fv\n", fvalue);

    MXC_ADC_SetExtScale(MXC_ADC_SCALE_1);
    internal_vol = MXC_ADC_StartConversion(MXC_ADC_CH_VCOREA);
    fvol = (2.44 / 0x3FF) * internal_vol;
    printf("vorea : %0.3f\n", fvol);

    update_adc_with_filter(fvalue, fvol);
}