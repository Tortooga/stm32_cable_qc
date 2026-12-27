#include "cable_test_routines.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "stm32f103xb.h"
#include "stm32f1xx.h"

#include "wires.h"

/*
    wire_index is the index of the wire being tested in wire_connections.
    the wire must be configured to be the output test wire in safe mode.
    wire_index < cable.connections_amount
*/
bool test_wire_for_signal_transmission_fault(CableConnection *cable, uint32_t wire_index)
{
    wire_output_set_reset(&cable->wire_connections[wire_index], true);

    return !wire_input_read(&cable->wire_connections[wire_index]);
}

/*
    wire_index is the index of the wire being tested in wire_connections.
    the wire must be configured to be the output test wire in safe mode.
    wire_index < cable.connections_amount
*/
bool test_wire_for_coupling(CableConnection *cable, uint32_t wire_index)
{
    wire_output_set_reset(&cable->wire_connections[wire_index], true);

    for (uint32_t i = 0; i < cable->connections_amount; i++)
    {
        if (i == wire_index)
        {
            continue;
        }

        if (wire_input_read(&cable->wire_connections[i]))
        {
            //if (i == 2) halt_and_report_error();
            return true;
        }
    }

    return false;
}

CableTestStatus evaluate_cable_test_status(bool signal_not_received_at_target, bool signal_received_at_wrong_terminal)
{
    // If the target input terminal did not recieve a signal, but a different terminal did, that means there is a missmatch between the connected terminals
    if (signal_not_received_at_target && signal_received_at_wrong_terminal)
    {
        return STATUS_TERMINAL_MISSMATCH;
    }

    // If the target and other terminals recieved a signal, that means there is a short in the circuit
    if (!signal_not_received_at_target && signal_received_at_wrong_terminal)
    {
        return STATUS_SHORT_CIRCUIT;
    }


    // If no input terminal recieved a signal, that means there is a gap in the circuit
    if (signal_not_received_at_target && !signal_received_at_wrong_terminal)
    {
        return STATUS_GAP_IN_CIRCUIT;
    }

    return STATUS_SUCCESS;
}

/*
    Runs cable test routines and reports their status.
    error_wire_index is only to be dereferenced if the return value is not STATUS_SUCCESS.
*/
CableTestStatus run_cable_test_routines(CableConnection *cable, uint32_t *error_wire_index)
{
    bool signal_not_received_at_target = false;
    bool signal_received_at_wrong_terminal = false;

    for (uint32_t wire_index = 0; wire_index < cable->connections_amount; wire_index++)
    {
        configure_cable_safe_mode_test(cable, wire_index);

        signal_not_received_at_target = test_wire_for_signal_transmission_fault(cable, wire_index);
        signal_received_at_wrong_terminal = test_wire_for_coupling(cable, wire_index);

        if (signal_not_received_at_target || signal_received_at_wrong_terminal)
        {
            *error_wire_index = wire_index;
            return evaluate_cable_test_status(signal_not_received_at_target, signal_received_at_wrong_terminal);        
        }
    }

    return STATUS_SUCCESS;
}