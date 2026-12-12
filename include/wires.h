#include <stdint.h>

#include "stm32f1xx.h"

/*
    Defines the attributes of a terminal on one end of a wire. 
    A given cable has one or more wires.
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

    //TODO: add "bool standby" if true it means both terminals are configured to input pulled down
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
    Configures a GPIO pin to general purpose output push-pull,
    with a maximum output speed of 2MHz. It initializes the pins 
    to LOW.
*/
void terminal_out_push_pull_init(WireTerminal *terminal);