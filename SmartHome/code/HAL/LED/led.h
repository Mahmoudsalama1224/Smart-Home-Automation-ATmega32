#ifndef LED_H_
#define LED_H_

#include "../../Common/std_types.h"

typedef enum { LED_RED, LED_GREEN, LED_BLUE, LED_COUNT } LED_ID;

void LEDS_init(void);
void LED_on(LED_ID id);
void LED_off(LED_ID id);

#endif
