/*
 * state_machine.c
 *
 *  Created on: Apr 6, 2025
 *      Author: juy13
 */

/*Include statements*/
#include "task_buttons.h"

static main_state current_main_state = STATE_NORMAL_OPERATION;
static display_state current_display_state = STATE_CURRENT_STEPS;
//static State current_unit_state = STATE_STARTUP;


void main_state_switcher(void)
{
    switch (current_main_state) {
        case STATE_TESTING:

            break;
        case STATE_NORMAL_OPERATION:

            break;

    }
}

void display_state_switcher(void)
{
    switch (current_display_state) {
        case STATE_CURRENT_STEPS:

            break;
        case STATE_GOAL_PROGRESS:

            break;
        case STATE_DISTANCE_TRAVELLED:

            break;

    }
}

//void unit_state_switcher(void)
//{
//    switch (current_unit_state) {
//        case STATE_STEPS:
//
//            break;
//        case STATE_PERCENTAGE:
//
//            break;
//    }
//}
