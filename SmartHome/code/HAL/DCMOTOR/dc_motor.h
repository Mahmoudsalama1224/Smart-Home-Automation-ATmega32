#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include "../../Common/std_types.h"

typedef enum { DCMOTOR_STOP, DCMOTOR_CW, DCMOTOR_ACW } DcMotor_State;

void DcMotor_Init(void);
void DcMotor_Rotate(DcMotor_State state, uint8 speed);

#endif
