#include "main.h"

extern void usart_write(char* data);
extern void clean_LED_stripes(void);

extern uint8_t action;
extern uint8_t anim_counter_bat;
extern uint8_t anim_counter_hyd;
extern uint8_t active_LEDs_bat;
extern uint8_t active_LEDs_hyd;
extern uint8_t bat_is_charging;
extern uint8_t hyd_is_charging;
extern uint8_t waiting_five_seconds;
extern uint8_t brightness_incr;
extern uint8_t bat_done;
extern uint8_t hyd_done;
extern uint8_t charging_anim_counter_bat;
extern uint8_t charging_anim_counter_hyd;
extern uint8_t animation_order;
extern uint8_t new_params_available;
extern uint8_t turn_off;

uint8_t demo_swtich = 0;


void USART2_IRQHandler(void)
{
	kt_usart_handle();
}

/* Timer 1 is used to control the time delay between count of the
 * turned-on LEDs during the turning on and off animation.*/
//void TIM1_BRK_UP_TRG_COM_IRQHandler(void) {
//	//usart_write("I have entered the TIM1_BRK_UP_TRG_COM_IRQHandler");
//	TIM1->CR1 &=~(1 << 0);	// Disable counter of TIM1
//	switch (action) {
//		case in_stand_by:
//			/* Is the power on button pressed start the timer */
//			if (GPIOB->IDR & (1 << 3)) {
//				if (waiting_five_seconds == 0) {
//					TIM14->CR1 |= (1 << 0);	// Enable counter of TIM14
//					waiting_five_seconds = 1;
//					TIM16->CCR1 = 200;		// Turn on LED ring of button permanently
//				}
//				/* When five seconds have passed which action. */
//				if (TIM14->SR & (1 << 0)) {
//					TIM14->SR &=~(1 << 0);	// Clear interrupt flag UIF
//					action = switch_system_state;
//					waiting_five_seconds = 0;
//				}
//			}
//			/* If the button is released before five seconds have
//			 * elapsed, reset the counter, so that the counter
//			 * can start again from zero next time the button is
//			 * pressed. */
//			else if (waiting_five_seconds == 1) {
//				TIM14->CR1 &=~(1 << 0);	// Disable counter of TIM14
//				TIM14->CNT = 0;
//				waiting_five_seconds = 0;
//				brightness_incr = 0;
//			}
//			else {
//				breathing_animation_LED();
//			}
//			TIM1->CR1 |= (1 << 0);
//			break;
//		/* This case statement waits until the system state is ON (for DEMO 5 s) */
//		case switch_system_state:
//			if (TIM14->SR & (1 << 0)) {
//				TIM14->CR1 &=~(1 << 0);	// Disable counter of TIM14
//				TIM14->SR &=~(1 << 0);	// Clear interrupt flag UIF
//				action = demo_1;
//				clean_LED_stripes();
//			}
//			else {
//				breathing_animation_LED_stripe();
//				TIM2->CR1 |= (1 << 0);	// Enable TIM2
//				TIM3->CR1 |= (1 << 0);	// Enable TIM3
//			}
//			break;
//		case incr_anim:
//			if ((bat_done == 1) && (hyd_done == 1)) {
//				TIM17->CCR1 = 0;	// Turn off LED ring of button 2
//				bat_done = 0;
//				hyd_done = 0;
//				// Turn on TIM14 so that after a duration of 30 seconds, demo_2
//				// switches to demo_1.
//				TIM14->ARR = 30000;
//				TIM14->CNT = 0;
//				TIM14->CR1 |= (1 << 0);
//				action = demo_2;//charging_state;
//				bat_is_charging = 0;
//				// The counter must be set to this value so that it starts from the
//				// very right.
//				charging_anim_counter_bat = (N_LEDs_bat - active_LEDs_bat) + 3;
//				TIM1->ARR = T_CHAR_ANIM;
//				TIM1->CR1 |= (1 << 0);	// Enable counter of TIM1
//			}
//			else if (animation_order == 0) {
//				animation_order = 1;
//				if (anim_counter_bat < active_LEDs_bat){
//					anim_counter_bat += 1;
//					set_state_of_charge_bat_tmp();
//					TIM3->CR1 |= (1 << 0);	// Enable counter of TIM3
//				}
//				else {
//					bat_done = 1;
//					TIM1->CR1 |= (1 << 0);	// Enable counter of TIM1
//				}
//			}
//			else if (animation_order == 1) {
//				animation_order = 0;
//				if (anim_counter_hyd < active_LEDs_hyd){
//					anim_counter_hyd += 1;
//					set_state_of_charge_hyd_tmp();
//					TIM2->CR1 |= (1 << 0);	// Enable counter of TIM2
//				}
//				else {
//					hyd_done = 1;
//					TIM1->CR1 |= (1 << 0);	// Enable counter of TIM1
//				}
//			}
//			break;
//		case decr_anim:
//			if ((bat_done == 1) && (hyd_done == 1)) {
//				TIM17->CCR1 = 0;	// Turn off LED ring of button 2
//				bat_done = 0;
//				hyd_done = 0;
//				action = demo_1;
//				TIM1->CR1 |= (1 << 0);	// Enable counter of TIM1
//			}
//			else if (animation_order == 0) {
//				animation_order = 1;
//				if (anim_counter_bat > 0){
//					anim_counter_bat -= 1;
//					set_state_of_charge_bat_tmp();
//					TIM3->CR1 |= (1 << 0);	// Enable counter of TIM2
//				}
//				else {
//					bat_done = 1;
//					TIM1->CR1 |= (1 << 0);	// Enable counter of TIM1
//				}
//			}
//			else if (animation_order == 1) {
//				animation_order = 0;
//				if (anim_counter_hyd > 0){
//					anim_counter_hyd -= 1;
//					set_state_of_charge_hyd_tmp();
//					TIM2->CR1 |= (1 << 0);	// Enable counter of TIM2
//				}
//				else {
//					hyd_done = 1;
//					TIM1->CR1 |= (1 << 0);	// Enable counter of TIM1
//				}
//			}
//			break;
//		case demo_1:
//			//TIM17->CCR1 = 0;
//			if (GPIOB->IDR & (1 << 4)){
//				TIM17->CCR1 = 100;	// Turn on LED ring of button 2
//				get_state_of_charge_bat();
//				get_state_of_charge_hyd();
//				action = incr_anim;
//				TIM1->ARR = T_INCR_ANIM;
//				TIM1->CR1 |= (1 << 0);
//			}
//			else {
//				set_sys_stat_colors_overlay1();
//				TIM2->CR1 |= (1 << 0);
//			}
//			break;
//		case demo_2:
//			if (GPIOB->IDR & (1 << 4) || (TIM14->SR & (1 << 0))){
//				TIM14->CR1 &=~(1 << 0);	// Disable counter of TIM14
//				TIM14->SR &=~(1 << 0);	// Clear interrupt flag UIF
//				action = decr_anim;
//				TIM1->ARR = T_INCR_ANIM;
//				TIM1->CR1 |= (1 << 0);
//			}
//			else {
//				set_state_of_charge_bat();
//				set_charging_animation_bat(GREEN_DARK);
//				//set_state_of_charge_hyd();
//				//TIM2->CR1 |= (1 << 0);
//				TIM3->CR1 |= (1 << 0);
//			}
//			break;
//		case charging_state:
//				if (GPIOB->IDR & (1 << 4)) {
//					action = decr_anim;
//					//TIM1->ARR = 25000;
//					TIM1->CR1 |= (1 << 0);	// Enable counter of TIM1
//				}
//				else {
//					if (new_params_available == 1) {
//						new_params_available = 0;
//						set_params();
//					}
//					//TIM1->ARR = 60000;
//					if (animation_order == 0) {
//						if (bat_is_charging != 2) {
//							set_charging_animation_bat(VIOLET);
//							TIM3->CR1 |= (1 << 0);	// Enable counter of TIM2
//						}
//						else {
//							set_state_of_charge_bat();
//							TIM3->CR1 |= (1 << 0);	// Enable counter of TIM2
//						}
//						animation_order = 1;
//					}
//					else {
//						if (hyd_is_charging != 2) {
//							set_charging_animation_hyd(VIOLET);
//							TIM2->CR1 |= (1 << 0);	// Enable counter of TIM2
//						}
//						else {
//							set_state_of_charge_hyd();
//							TIM2->CR1 |= (1 << 0);	// Enable counter of TIM2
//						}
//						animation_order = 0;
//					}
//				}
//			break;
//		default:
//			break;
//	}
//	TIM1->SR &=~(1 << 0);	// Clear interrupt flag UIF
//}


// The ISR of TIM14 is used as a Systick Timer with an execution period of 1 ms
void TIM14_IRQHandler(void) {

	kt_tick_handler();
	//usart_write("I have executed the TIM14 IRQHandler");
	//TIM14->CR1 &=~(1 << 0);
	//charging_anim_counter_hyd = 0;
	//action = decr_anim;
	//TIM1->CR1 |= (1 << 0);
	TIM14->SR &=~(1 << 0);
}


/* TIM2 and TIM3 update events generate DMA requests to fetch the
 * data to be written into TIM2->CCR2 and TIM3->CCR2.
 * DMA1_Channel2_3_IRQHandler() is called when the data transfer
 * is complete. */
void DMA1_Channel2_3_IRQHandler(void) {
	if (DMA1->ISR & (1 << 9)) {						// Check if transfer complete flag is set
		TIM3->CCR2 = 0;								// Ensure that TIM3 Channel 2 is low
		TIM3->CR1	&=~(1 << 0);					// Turn off counter of TIM3
		DMA1_Channel3->CCR &=~(1 << 0);				// Disable DMA channel
		DMA1_Channel3->CNDTR = total_count_bat + 2;	// Refresh number of data to transfer
		DMA1_Channel3->CCR |= (1 << 0);				// Enable DMA channel
		TIM1->CR1	|= (1 << 0);					// Enable counter of TIM1
		DMA1->IFCR |= (1 << 9);						// Clear transfer complete flag for channel 2
	}
	if (DMA1->ISR & (1 << 5)) {						// Check if transfer complete flag is set
		TIM2->CCR2 = 0;								// Ensure that TIM2 Channel 2 is low
		TIM2->CR1	&=~(1 << 0);					// Turn off counter of TIM2
		DMA1_Channel2->CCR &=~(1 << 0);				// Disable DMA channel
		DMA1_Channel2->CNDTR = total_count_hyd + 2;	// Refresh number of data to transfer
		DMA1_Channel2->CCR |= (1 << 0);				// Enable DMA channel
		TIM1->CR1	|= (1 << 0);					// Enable counter of TIM1
		DMA1->IFCR |= (1 << 5);						// Clear transfer complete flag for channel 2
	}
}
