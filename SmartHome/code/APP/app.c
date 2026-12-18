#include "../Common/std_types.h"
#include <util/delay.h>
#include "app.h"
#include "../MCAL/ADC/adc.h"
#include "../HAL/LCD/lcd.h"
#include "../HAL/LED/led.h"
#include "../HAL/BUZZER/buzzer.h"
#include "../HAL/DCMOTOR/dc_motor.h"
#include "../HAL/FLAME/flame_sensor.h"
#include "../HAL/FLAME/flame_sensor_cfg.h"
#include "../HAL/LM35/lm35.h"
#include "../HAL/LDR/ldr.h"

static void APP_lightControl(uint16 light)
{
    if (light <= 15)
    {
        LED_on(LED_RED);
        LED_on(LED_GREEN);
        LED_on(LED_BLUE);
    }
    else if (light <= 50)
    {
        LED_on(LED_RED);
        LED_on(LED_GREEN);
        LED_off(LED_BLUE);
    }
    else if (light <= 70)
    {
        LED_on(LED_RED);
        LED_off(LED_GREEN);
        LED_off(LED_BLUE);
    }
    else
    {
        LED_off(LED_RED);
        LED_off(LED_GREEN);
        LED_off(LED_BLUE);
    }
}

static uint8 APP_fanControl(uint8 temperature)
{
    uint8 speed;
    if (temperature >= 40) speed = 100;
    else if (temperature >= 35) speed = 75;
    else if (temperature >= 30) speed = 50;
    else if (temperature >= 25) speed = 25;
    else speed = 0;

    if (speed > 0) DcMotor_Rotate(DCMOTOR_CW, speed);
    else DcMotor_Rotate(DCMOTOR_STOP, 0);
    return speed;
}

static void APP_fireAlert(void)
{
    LCD_clearScreen();
    LCD_displayStringRowColumn(0, 0, "Critical alert!");
    Buzzer_on();
    while (FlameSensor_getValue() == FLAME_SENSOR_FIRE_LEVEL);
    Buzzer_off();
    LCD_clearScreen();
}

static void APP_updateDisplay(uint8 fan_speed, uint8 temperature, uint16 light)
{
    LCD_displayStringRowColumn(0, 0, (fan_speed > 0) ? "FAN is ON " : "FAN is OFF");
    LCD_displayStringRowColumn(1, 0, "Temp=");
    LCD_displayIntegerWidth(temperature, 2);
    LCD_displayString(" LDR=");
    LCD_displayIntegerWidth(light, 3);
    LCD_displayCharacter(37);
}

void APP_init(void)
{
    ADC_init();
    LCD_init();
    LEDS_init();
    Buzzer_init();
    DcMotor_Init();
    FlameSensor_init();
}

void APP_run(void)
{
    uint8 temperature;
    uint16 light;
    uint8 fan_speed;

    while (1)
    {
        if (FlameSensor_getValue() == FLAME_SENSOR_FIRE_LEVEL)
        {
            APP_fireAlert();
        }
        temperature = LM35_getTemperature();
        light = LDR_getLightIntensity();
        APP_lightControl(light);
        fan_speed = APP_fanControl(temperature);
        APP_updateDisplay(fan_speed, temperature, light);
        _delay_ms(100);
    }
}
