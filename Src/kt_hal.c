/*
 * kt_hal.c
 *
 *  Created on: Jan 11, 2026
 *      Author: korkut
 */


#include "main.h"


uint8_t debug_tick = 0;

uint16_t sys_run_counter_ms = 0;
uint16_t sys_run_counter_s = 0;


extern uint8_t debug_reg;


void kt_system_init(void) {
	TIM1->ARR = 1; // Set TIM1 period to 1 ms
	TIM1->CR1 |= (1 << 0);
}


void kt_main_loop(void) {

	if (debug_reg & DEBUG_PRINT_SCREEN) {
		handle_debug_menu();
		debug_reg &=~DEBUG_PRINT_SCREEN;
	}
}


void kt_tick_handler(void) {

	if (debug_tick == DEBUG_TICK) {
		debug_reg |= DEBUG_PRINT_SCREEN;
		debug_tick = 0;
	}
	else {
		debug_tick++;
	}

	if (sys_run_counter_ms == 1000) {
		sys_run_counter_s++;
		sys_run_counter_ms = 0;
		GPIOB->ODR ^= (1 << 3); // Turn green user LED on and off
	}
	else {
		sys_run_counter_ms++;
	}
}
