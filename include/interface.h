#include <stdint.h>
#include <stdbool.h>

#include "stm32f103xb.h"
#include "stm32f1xx.h"

#define OUT_ACK_PORT GPIOB
#define OUT_ACK_PIN_INDEX 13

#define OUT_REQ_PORT GPIOB
#define OUT_REQ_PIN_INDEX 14

#define IN_REQ_PORT GPIOA
#define IN_REQ_PIN_INDEX 8

#define OUT_ERR_WIRE_1_PORT GPIOB
#define OUT_ERR_WIRE_1_PIN_INDEX 6

#define OUT_ERR_WIRE_0_PORT GPIOB
#define OUT_ERR_WIRE_0_PIN_INDEX 7

#define OUT_STATUS_1_PORT GPIOB
#define OUT_STATUS_1_PIN_INDEX 8

#define OUT_STATUS_0_PORT GPIOB
#define OUT_STATUS_0_PIN_INDEX 9

typedef enum 
{
    STATUS_SUCCESS = 0,
    STATUS_SHORT_CIRCUIT = 1,
    STATUS_GAP_IN_CIRCUIT = 2,
    STATUS_TERMINAL_MISSMATCH =3
} CableTestStatus;

/*
    Configures gpio for all the interface componenents
*/
void configure_interface_gpio(void);

/*
    Writes the status value in binary onto the status LED's
*/
void update_status_leds(CableTestStatus status);

/*
    Updates the status of the gpio pin driving the OUT_ACK led.
*/
void update_out_ack_led(bool value);