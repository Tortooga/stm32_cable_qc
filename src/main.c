#include <stdint.h>
#include <stdbool.h>

#include "cable_test_routines.h"
#include "stm32f103xb.h"
#include "stm32f1xx.h"
#include "hardware.h"
#include "interface.h"

int main(void)
{
    /* Enabling GPIO Clocks */

    gpio_clock_enable(GPIOA);
    gpio_clock_enable(GPIOB);


    /* Configuring Wires And Constructing Cable */

    WireConnection wires[] = {
        [0] = {
            .input_terminal = {GPIOA, 8},
            .output_terminal = {GPIOA, 3},
        },

        [1] = {
            .input_terminal = {GPIOA, 9},
            .output_terminal = {GPIOA, 2},
        },

        [2] = {
            .input_terminal = {GPIOA, 10},
            .output_terminal = {GPIOA, 1},
        },

        [3] = {
            .input_terminal = {GPIOA, 11},
            .output_terminal = {GPIOA, 0},
        }
    };

    CableConnection cable = {
        .wire_connections = wires,
        .connections_amount = 4
    };


    /* Configuring GPIO Pins For The Interface */
    
    configure_interface_gpio();


    /* Main Loop */

    bool button_released = true;
    bool req_status = false;
    
    uint32_t err_wire_index;
    CableTestStatus cable_test_status;

    while (true)
    {   
        if (read_in_req_button())
        {
            if (button_released)
            {
                // Raising the request flag.
                req_status = true;
                update_out_req_led(true);

                // So the same continuous press does not trigger multiple reqs. 
                button_released = false;
            }
        }
        else
        {
            button_released = true;
        }

        // If there is a pending request.
        if (req_status)
        {
            // Reseting left-over status from previous test, while keeping flags.
            reset_interface_status_leds();
            
            // Raising the acknowledgement flag.
            update_out_ack_led(true);
            
            // Running cable test routines.
            cable_test_status =  run_cable_test_routines(
                &cable, 
                &err_wire_index
            );

            // Displaying results.
            update_out_status_leds(cable_test_status);

            if (cable_test_status != STATUS_SUCCESS)
            {
                update_out_err_wire_leds(err_wire_index);
            }

            // Lowering REQ flag
            req_status = false;
            update_out_req_led(false);

            // Lowering ACK flag
            update_out_ack_led(false);
        }
    }
}