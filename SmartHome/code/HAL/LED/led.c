#include "led.h"
#include "led_cfg.h"
#include "../../MCAL/GPIO/gpio.h"

#if (LED_LOGIC == LED_POSITIVE_LOGIC)
#define LED_ON_LEVEL LOGIC_HIGH
#define LED_OFF_LEVEL LOGIC_LOW
#else
#define LED_ON_LEVEL LOGIC_LOW
#define LED_OFF_LEVEL LOGIC_HIGH
#endif

typedef struct
{
    uint8 port;
    uint8 pin;
} LED_Config;

static const LED_Config g_leds[LED_COUNT] =
{
    { LED_RED_PORT_ID, LED_RED_PIN_ID },
    { LED_GREEN_PORT_ID, LED_GREEN_PIN_ID },
    { LED_BLUE_PORT_ID, LED_BLUE_PIN_ID }
};

void LEDS_init(void)
{
    uint8 i;
    for (i = 0; i < LED_COUNT; i++)
    {
        GPIO_setupPinDirection(g_leds[i].port, g_leds[i].pin, PIN_OUTPUT);
        GPIO_writePin(g_leds[i].port, g_leds[i].pin, LED_OFF_LEVEL);
    }
}

void LED_on(LED_ID id)
{
    if (id >= LED_COUNT) return;
    GPIO_writePin(g_leds[id].port, g_leds[id].pin, LED_ON_LEVEL);
}

void LED_off(LED_ID id)
{
    if (id >= LED_COUNT) return;
    GPIO_writePin(g_leds[id].port, g_leds[id].pin, LED_OFF_LEVEL);
}
