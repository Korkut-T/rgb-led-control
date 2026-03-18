/* main.h */

#ifndef MAIN_H_
#define MAIN_H_

#include <stdio.h>
#include <string.h>
#include "stm32f042x6.h"
#include "peripheral_init.h"
#include "kt_hal.h"
#include "led_state_machine.h"
#include "led_driver.h"
#include "kt_usart.h"


#define TRUE	1
#define FALSE	0

#define WHITE		0
#define YELLOW		1
#define RED			2
#define BLUE_LIGHT 	3
#define BLUE_DARK	4
#define GREEN_LIGHT	5
#define GREEN_DARK	6
#define VIOLET		7
#define LIGHT_OFF	8

#define WS28xx_0		3
#define WS28xx_1		6
#define N_LEDs_bat		15
#define N_LEDs_hyd		15
/*
 * The following seven defines must be in the given order, i.e.
 * the number of for example LED_Status must be smaller than the
 * number given to LED_Network. Otherwise the program will not
 * work. All numbers must be a number between 1 and 60.
 */
#define LED_Power		3
#define LED_Display		7
#define LED_Status		10
#define LED_Network		28
#define LED_Internet	32
#define LED_PV			36
#define LED_Water		40
#define LED_Heating		44
#define LED_Air			48
#define total_count_bat			24 * N_LEDs_bat - 1
#define total_count_hyd			24 * N_LEDs_hyd - 1
#define LED_Power_count_lo		24 * (LED_Power - 1)
#define LED_Power_count_up		24 * LED_Power
#define LED_Display_count_lo	24 * (LED_Display - 1)
#define LED_Display_count_up	24 * LED_Display
#define LED_Status_count_lo		24 * (LED_Status - 1)
#define LED_Status_count_up 	24 * LED_Status
#define LED_Network_count_lo	24 * (LED_Network - 1)
#define LED_Network_count_up	24 * LED_Network
#define LED_Internet_count_lo	24 * (LED_Internet - 1)
#define LED_Internet_count_up	24 * LED_Internet
#define LED_PV_count_lo			24 * (LED_PV - 1)
#define LED_PV_count_up			24 * LED_PV
#define LED_Water_count_lo		24 * (LED_Water - 1)
#define LED_Water_count_up		24 * LED_Water
#define LED_Heating_count_lo	24 * (LED_Heating - 1)
#define LED_Heating_count_up	24 * LED_Heating
#define LED_Air_count_lo		24 * (LED_Air - 1)
#define LED_Air_count_up		24 * LED_Air

#define in_stand_by			1
#define switch_system_state	2
#define incr_anim			3
#define decr_anim			4
#define demo_1				5
#define demo_2				6
#define charging_state		7


#define T_INCR_ANIM			15
#define T_CHAR_ANIM			85



/*********************************/
/* Stuff for task scheduler part */
/*********************************/

/* Some stack memory calculations */
#define SIZE_TASK_STACK			512U
#define SIZE_SCHED_STACK		512U

#define SRAM_START				0x20000000U
#define SIZE_SRAM				((6) * (1024))
#define SRAM_END				((SRAM_START) + (SIZE_SRAM))

#define T1_STACK_START			SRAM_END
#define T2_STACK_START			((SRAM_END) - (1 * SIZE_TASK_STACK))
#define T3_STACK_START			((SRAM_END) - (2 * SIZE_TASK_STACK))
#define T4_STACK_START			((SRAM_END) - (3 * SIZE_TASK_STACK))
#define IDLE_STACK_START		((SRAM_END) - (4 * SIZE_TASK_STACK))
#define SCHED_STACK_START		((SRAM_END) - (5 * SIZE_TASK_STACK))

#define TICK_HZ 				1U
#define SYSTICK_TIM_CLK			48000000U

#define MAX_TASKS				5

#define DUMMY_XPSR				0x01000000U

#define TASK_READY_STATE		0x00
#define TASK_BLOCKED_STATE		0xFF

#define INTERRUPT_DISABLE()	do{__asm volatile ("MOV R0, #0x1"); __asm volatile ("MSR PRIMASK, R0");} while(0)
#define INTERRUPT_ENABLE()	do{__asm volatile ("MOV R0, #0x0"); __asm volatile ("MSR PRIMASK, R0");} while(0)

void set_params(void);

#endif
