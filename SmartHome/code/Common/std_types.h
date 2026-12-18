#ifndef STD_TYPES_H_
#define STD_TYPES_H_

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned long uint32;

typedef enum
{
    LOGIC_LOW = 0,
    LOGIC_HIGH = 1
} LogicType;

#endif
