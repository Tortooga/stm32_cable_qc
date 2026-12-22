#ifndef CABLE_TEST_ROUTINES_H
#define CABLE_TEST_ROUTINES_H

#include <stdint.h>

typedef enum 
{
    STATUS_SUCCESS = 0,
    STATUS_SHORT_CIRCUIT = 1,
    STATUS_GAP_IN_CIRCUIT = 2,
    STATUS_TERMINAL_MISSMATCH =3
} CableTestStatus;

#endif