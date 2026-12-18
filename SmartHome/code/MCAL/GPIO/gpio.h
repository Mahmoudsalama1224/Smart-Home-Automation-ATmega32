#ifndef GPIO_H_
#define GPIO_H_

#include "../../Common/std_types.h"

typedef enum { PORTA_ID, PORTB_ID, PORTC_ID, PORTD_ID } GPIO_PortId;
typedef enum { PIN0_ID, PIN1_ID, PIN2_ID, PIN3_ID, PIN4_ID, PIN5_ID, PIN6_ID, PIN7_ID } GPIO_PinId;
typedef enum { PIN_INPUT, PIN_OUTPUT } GPIO_PinDirection;
typedef enum { PORT_INPUT = 0x00, PORT_OUTPUT = 0xFF } GPIO_PortDirection;

void GPIO_setupPinDirection(uint8 port, uint8 pin, GPIO_PinDirection direction);
void GPIO_writePin(uint8 port, uint8 pin, LogicType value);
LogicType GPIO_readPin(uint8 port, uint8 pin);
void GPIO_setupPortDirection(uint8 port, GPIO_PortDirection direction);
void GPIO_writePort(uint8 port, uint8 value);
uint8 GPIO_readPort(uint8 port);

#endif
