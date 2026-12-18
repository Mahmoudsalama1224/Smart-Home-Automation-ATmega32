#include <avr/io.h>
#include "gpio.h"

#define NUM_OF_PORTS 4
#define NUM_OF_PINS 8

static volatile uint8 * const g_ddr[NUM_OF_PORTS] = { &DDRA, &DDRB, &DDRC, &DDRD };
static volatile uint8 * const g_port[NUM_OF_PORTS] = { &PORTA, &PORTB, &PORTC, &PORTD };
static volatile uint8 * const g_pin[NUM_OF_PORTS] = { &PINA, &PINB, &PINC, &PIND };

void GPIO_setupPinDirection(uint8 port, uint8 pin, GPIO_PinDirection direction)
{
    if (port >= NUM_OF_PORTS || pin >= NUM_OF_PINS) return;
    if (direction == PIN_OUTPUT) *g_ddr[port] |= (1 << pin);
    else *g_ddr[port] &= ~(1 << pin);
}

void GPIO_writePin(uint8 port, uint8 pin, LogicType value)
{
    if (port >= NUM_OF_PORTS || pin >= NUM_OF_PINS) return;
    if (value == LOGIC_HIGH) *g_port[port] |= (1 << pin);
    else *g_port[port] &= ~(1 << pin);
}

LogicType GPIO_readPin(uint8 port, uint8 pin)
{
    if (port >= NUM_OF_PORTS || pin >= NUM_OF_PINS) return LOGIC_LOW;
    return (*g_pin[port] & (1 << pin)) ? LOGIC_HIGH : LOGIC_LOW;
}

void GPIO_setupPortDirection(uint8 port, GPIO_PortDirection direction)
{
    if (port >= NUM_OF_PORTS) return;
    *g_ddr[port] = direction;
}

void GPIO_writePort(uint8 port, uint8 value)
{
    if (port >= NUM_OF_PORTS) return;
    *g_port[port] = value;
}

uint8 GPIO_readPort(uint8 port)
{
    if (port >= NUM_OF_PORTS) return 0;
    return *g_pin[port];
}
