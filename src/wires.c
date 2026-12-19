#include <stdbool.h>
#include <stdint.h>

#include "stm32f1xx.h"
#include "wires.h"
#include "hardware.h"

void halt_and_report_error(void)
{
    // Enabling GPIO clock
    gpio_clock_enable(DEBUG_LED_PORT);

    // Initialising pin to output
    gpio_pin_push_pull_init(DEBUG_LED_PORT, DEBUG_LED_PIN_INDEX);

    // Setting pin to high.
    gpio_pin_set_reset(DEBUG_LED_PORT, DEBUG_LED_PIN_INDEX, true);

    while (true);
}

/*
    Configures each pin according to its terminal
*/
void configure_test_wire(WireConnection *wire)
{
    // ODR bit initialised to 0
    gpio_pin_push_pull_init(wire->output_terminal.port, wire->output_terminal.pin_index);

    gpio_pin_input_pull_down_init(wire->input_terminal.port, wire->input_terminal.pin_index);
}

/* 
    Both input and output terminals are set to input by default to avoid output contention
*/
void configure_wire_to_safe_mode_default(WireConnection *wire)
{
    gpio_pin_input_pull_down_init(wire->input_terminal.port, wire->input_terminal.pin_index);
    gpio_pin_input_pull_down_init(wire->output_terminal.port, wire->output_terminal.pin_index);
}

/*
    connection_index is the index of the connection to be tested in cable.wire_connections.
    Configures the pin corresponding to the output terminal on the wire being tested to output.
    For safety, all other pins are configured to input pulled down.
    connection_index < cable.connections_amount.
*/
void configure_cable_safe_mode_test(CableConnection *cable, uint32_t test_connection_index)
{
    for (uint32_t i = 0; i < cable->connections_amount; i++)
    {
        if (i == test_connection_index)
        {
            continue;
        }

        configure_wire_to_safe_mode_default(&cable->wire_connections[i]);
    }

    configure_test_wire(&cable->wire_connections[test_connection_index]);
}

/*
    Validates that the pin corresponding to a wire's output terminal is configured to output.
    sets/resets output pin.
*/
void wire_output_set_reset(WireConnection *wire, bool set)
{
    if (get_pin_state(wire->output_terminal.port, wire->output_terminal.pin_index) != PIN_CONF_OUT)
    {
        halt_and_report_error();
    }

    /* All other pins are guaranteed to be configured to input pulled down */

    gpio_pin_set_reset(wire->output_terminal.port, wire->output_terminal.pin_index, set);
}

/*
    Returns the input state of the input terminal pin. 
*/
bool wire_input_read(WireConnection *wire)
{
    /* Input terminal pins are always configured to input */

    return gpio_pin_input_read(wire->input_terminal.port, wire->input_terminal.pin_index);
}