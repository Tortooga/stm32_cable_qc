#include <stdint.h>

#include "stm32f1xx.h"

#define DEBUG_LED_PIN_INDEX 12
#define DEBUG_LED_PORT GPIOB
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