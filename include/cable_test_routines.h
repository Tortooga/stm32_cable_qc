#ifndef CABLE_TEST_ROUTINES_H
#define CABLE_TEST_ROUTINES_H

#include <stdint.h>

#include "wires.h"

typedef enum 
{
    STATUS_SUCCESS = 0,
    STATUS_SHORT_CIRCUIT = 1,
    STATUS_GAP_IN_CIRCUIT = 2,
    STATUS_TERMINAL_MISSMATCH = 3
} CableTestStatus;

/*
    Runs cable test routines and reports their status.
    error_wire_index is only to be dereferenced if the return value is not STATUS_SUCCESS.
*/
CableTestStatus run_cable_test_routines(CableConnection *cable, uint32_t *error_wire_index);

#endif