#include "main.h"


extern uint32_t test_counter;


void USART2_IRQHandler(void)
{
	kt_usart_handle();
}


/* Timer 1 is used to control the time delay between count of the
 * turned-on LEDs during the turning on and off animation.*/
void TIM1_BRK_UP_TRG_COM_IRQHandler(void) {
	led_handler();
	TIM1->SR &=~(1 << 0);	// Clear interrupt flag UIF
	//TIM1->CR1 |= (1 << 0);
}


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
	test_counter++;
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
