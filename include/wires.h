#ifndef WIRES_H
#define WIRES_H

#include <stdint.h>
#include <stdbool.h>

#include "stm32f1xx.h"

#define DEBUG_LED_PIN_INDEX 12
#define DEBUG_LED_PORT GPIOB

/*
    Defines the attributes of a terminal on one end of a wire. 
    A given cable has one or more wires.
    GPIO peripheral clocks are assumed to be enabled.
*/
typedef struct 
{
    GPIO_TypeDef *port;
    uint8_t pin_index;
} WireTerminal;

/*
    Represents the connection between two terminals (facilited by a wire).
*/
typedef struct 
{
    WireTerminal input_terminal;
    WireTerminal output_terminal;
} WireConnection;

/*
    A collection of wire connections is a cable connection.
*/
typedef struct
{
    WireConnection *wire_connections;
    uint32_t connections_amount;
} CableConnection;

/*
    Configures and enables the pin driving the debug led.
*/
void halt_and_report_error(void);

/*
    connection_index is the index of the connection to be tested in cable.wire_connections.
    Configures the pin corresponding to the output terminal on the wire being tested to output.
    For safety, all other pins are configured to input pulled down.
    connection_index <= cable.connections_amount.
*/
void configure_cable_safe_mode_test(CableConnection *cable, uint32_t test_connection_index);

/*
    Validates that the pin corresponding to a wire's output terminal is configured to output.
    sets/resets output pin.
*/
void wire_output_set_reset(WireConnection *wire, bool set);

/*
    Returns the input state of the input terminal pin. 
*/
bool wire_input_read(WireConnection *wire);

#endif 