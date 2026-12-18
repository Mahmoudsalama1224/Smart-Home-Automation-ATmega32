#include "flame_sensor.h"
#include "flame_sensor_cfg.h"
#include "../../MCAL/GPIO/gpio.h"

void FlameSensor_init(void)
{
    GPIO_setupPinDirection(FLAME_SENSOR_PORT_ID, FLAME_SENSOR_PIN_ID, PIN_INPUT);
}

uint8 FlameSensor_getValue(void)
{
    return (uint8)GPIO_readPin(FLAME_SENSOR_PORT_ID, FLAME_SENSOR_PIN_ID);
}
