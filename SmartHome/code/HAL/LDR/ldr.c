#include "ldr.h"
#include "ldr_cfg.h"
#include "../../MCAL/ADC/adc.h"

uint16 LDR_getLightIntensity(void)
{
    uint16 adc_value = ADC_readChannel(LDR_SENSOR_CHANNEL_ID);
    return (uint16)(((uint32)adc_value * LDR_SENSOR_MAX_LIGHT_INTENSITY * ADC_REF_VOLT_MV) /
                    (ADC_MAXIMUM_VALUE * LDR_SENSOR_MAX_VOLT_MV));
}
