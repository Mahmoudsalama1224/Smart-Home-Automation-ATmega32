#ifndef ADC_H_
#define ADC_H_

#include "../../Common/std_types.h"

#define ADC_MAXIMUM_VALUE 1023UL
#define ADC_REF_VOLT_MV 2560UL

void ADC_init(void);
uint16 ADC_readChannel(uint8 channel_num);

#endif
