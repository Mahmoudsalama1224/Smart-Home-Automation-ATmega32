#include "lm35.h"
#include "lm35_cfg.h"
#include "../../MCAL/ADC/adc.h"

uint8 LM35_getTemperature(void)
{
    uint16 adc_value = ADC_readChannel(LM35_SENSOR_CHANNEL_ID);
    return (uint8)(((uint32)adc_value * LM35_SENSOR_MAX_TEMPERATURE * ADC_REF_VOLT_MV) /
                   (ADC_MAXIMUM_VALUE * LM35_SENSOR_MAX_VOLT_MV));
}
