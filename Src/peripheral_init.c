/*
 * Initialization functions for the peripherals
 */

#include "main.h"

void Error_handler(void);

extern uint8_t color_buffer_L[N_LEDs_hyd * 24];
extern uint8_t color_buffer_R[N_LEDs_hyd * 24];

void Pin_Config(void)
{
	RCC->AHBENR |= (1 << 17) | (1 << 18); //Enable GPIOA and GPIOB peripheral clock
	RCC->APB1ENR |= (1 << 25);	// Enable CAN clock

	/* Enable SYSCFG clock, required for external interrupts */
	//RCC->APB2ENR	|= (1 << 0);

	//GPIOB->MODER &=~(3 << 6);
	//GPIOB->MODER |= (1 << 6);
	//GPIOB->PUPDR &=~(3 << 6);

	// Configure PB3 as output (green user LED)
	GPIOB->MODER &=~(3 << 6);
	GPIOB->MODER |= (1 << 6);

	/* Set PA2 as USART2_TX and PA15 as USART2_RX */
	GPIOA->MODER &=~(3 << 4);
	GPIOA->MODER |= (2 << 4);
	GPIOA->AFR[0] &=~(0xf << 8);
	GPIOA->AFR[0] |= (1 << 8);

	GPIOA->MODER &=~(3 << 30);
	GPIOA->MODER |= (2 << 30);
	GPIOA->AFR[1] &=~(0xf << 28);
	GPIOA->AFR[1] |= (1 << 28);

//	/* PA11 as CAN_Rx and PA12 as CAN Tx */
//	GPIOA->MODER &=~(3 << 22);		// Clear PA11 mode bits
//	GPIOA->MODER |= (2 << 22);		// Set PA11 in alternate function mode
//	GPIOA->OSPEEDR |= (3 << 22);	// Set PA11 I/O speed to high
//	GPIOA->PUPDR &=~(3 << 22);		// Clear PA11 pull-up/pull-down bits
//	//GPIOA->PUPDR |= (1 << 22);		// Enable pull-up resistor for PA11
//	GPIOA->AFR[1] &=~(0xf << 12);	// Clear PA11 alternate function selection bits
//	GPIOA->AFR[1] |= (4 << 12);		// Select AF4 to multiplex CAN_Rx to PA11
//
//	GPIOA->MODER &=~(3 << 24);		// Clear PA12 mode bits
//	GPIOA->MODER |= (2 << 24);		// Set PA12 in alternate function mode
//	GPIOA->OSPEEDR |= (3 << 24);	// Set PA12 I/O speed to high
//	GPIOA->PUPDR &=~(3 << 24);		// Clear PA12 pull-up/pull-down bits
//	GPIOA->AFR[1] &=~(0xf << 16);	// Clear PA12 alternative function selection bits
//	GPIOA->AFR[1] |= (4 << 16);		// Select AF4 to multiplex CAN_Tx to PA12
//
//	GPIOA->MODER	&=~(3 << 20);		// Clear PA10 mode bits
//	GPIOA->MODER	|= (1 << 20);		// Set PA10 to general purpose output mode
//	GPIOA->PUPDR	&=~(3 << 20);		// No pull-up, no pull-down
//	GPIOA->PUPDR	|= (2 << 20);		// No pull-up, no pull-down
//	GPIOA->ODR		&=~(1 << 10);		// Enable CAN transceiver chip

	/* Configure PA1 as TIM2 CH2 output */
	GPIOA->MODER	&=~(3 << 2);	// Clear bits
	GPIOA->MODER	|= (2 << 2);	// Set PA1 to alternate function
	GPIOA->OTYPER	&=~(1 << 1);	// Set output type to push-pull
	GPIOA->OSPEEDR	|= (3 << 2);	// Set output speed to very fast
	GPIOA->PUPDR	&=~(3 << 2);	// No internal pull-up pull-down enabled
	GPIOA->AFR[0] 	&=~(15 << 4);	// Clear bits
	GPIOA->AFR[0] 	|= (2 << 4);	// Select AF2 for PA1 (TIM2 CH2)

	/* Configure PB5 as TIM3 CH2 output */
	GPIOB->MODER	&=~(3 << 10);	// Clear bits
	GPIOB->MODER	|= (2 << 10);	// Set PB5 to alternate function
	GPIOB->OTYPER	&=~(1 << 5);	// Set output type to push-pull
	GPIOB->OSPEEDR	|= (3 << 10);	// Set output speed to very fast
	GPIOB->PUPDR	&=~(3 << 10);	// No internal pull-up pull-down enabled
	GPIOB->AFR[0] 	&=~(15 << 20);	// Clear bits
	GPIOB->AFR[0] 	|= (1 << 20);	// Select AF1 for PB5 (TIM3 CH2)
}


void CAN_Init(void)
{
	/* CAN Peripheral Configurations */
	CAN->MCR |= (1 << 0);			// Request initialization by setting the INRQ bit
	while(!(CAN->MSR & (1 << 0)));	// Wait until hardware is ready for initialization

	CAN->MCR &=~(1 << 1); // Exit sleep mode
	CAN->BTR = 0x001C000B;	// t_q: 0.25 µs, t_BS1: 3.25 µs, t_BS2: 0.5 µs, bit rate: 250 kbit/s
	//CAN->BTR |= (1 << 31);	// Put CAN into silent mode (listen-only)
	//CAN->BTR |= (1 << 30);	// Put CAN into loopback mode
	//CAN->MCR |= (1 << 6);	// Automatic Bus-Off Management on

	CAN->MCR &=~(1 << 0);			// End initialization
	while(CAN->MSR & (1 << 0));		// Wait until hardware leaves initialization mode

	/* CAN Filter Configurations */
	/* Two 16-bit filters, identifier mask, filter assigned to FIFO0 (CAN->FFA1R &=~(1 << 0);) */
	CAN->FMR |= (1 << 0);	// Enter filter initialization mode
	//CAN->FM1R |= (1 << 0);	// Two 32-bit registers of filter bank0 are in identifier list mode
	//CAN->FS1R |= (1 << 0);	// Single 32-bit scale configuration
	CAN->FA1R |= (1 << 0) | (1 << 1) | (1 << 2);	// Activate filter 0, 1, and 2
	CAN->sFilterRegister[0].FR1 = (0x123 << 5) | (0xFFE0U << 16); // 0xFFE0 means that all bits of the identifier matter
	CAN->sFilterRegister[0].FR2 = (0x125 << 5) | (0xFFE0U << 16);
	CAN->sFilterRegister[1].FR1 = (0x127 << 5) | (0xFFE0U << 16);
	CAN->sFilterRegister[1].FR2 = (0x129 << 5) | (0xFFE0U << 16);
	CAN->sFilterRegister[2].FR1 = (0x12B << 5) | (0xFFE0U << 16);
	CAN->sFilterRegister[2].FR2 = (0x12D << 5) | (0xFFE0U << 16);
	CAN->FMR &=~(1 << 0);	// Exit filter initialization mode

	CAN->IER |= (1 << 1);	// Enable FIFO message pending interrupt

	NVIC_SetPriority(CEC_CAN_IRQn, 11);
	NVIC_EnableIRQ(CEC_CAN_IRQn);
}


void Timer_Config(void)
{
	/* Enable the peripheral clock signals for the timers */
	RCC->APB2ENR	|= (1 << 11);	// Enable TIM1 peripheral clock
	RCC->APB1ENR	|= (1 << 0);	// Enable TIM2 peripheral clock
	RCC->APB1ENR	|= (1 << 1);	// Enable TIM3 peripheral clock
	RCC->APB1ENR	|= (1 << 8);	// Enable TIM14 peripheral clock
	RCC->APB2ENR	|= (1 << 17);	// Enable TIM16 peripheral clock
	RCC->APB2ENR	|= (1 << 18);	// Enable TIM17 peripheral clock

	/* Configure TIM11 which controls the time delay used in the
	 * animation which shows the state of charge */
	TIM1->CR1	|= (1 << 2);	// Only counter overflow will generate an interrupt
	TIM1->DIER	|= (1 << 0);	// Enable update interrupt
	TIM1->PSC	= 47999;		// Set TIM16 clock period as new: 1 ms old: 1 us
	TIM1->ARR	= 10;			// Set TIM16 period as new: 10 ms old: 4 ms

	NVIC_SetPriority(TIM1_BRK_UP_TRG_COM_IRQn, 9);
	NVIC_EnableIRQ(TIM1_BRK_UP_TRG_COM_IRQn);

	/* Configure TIM3 which generates the PWM signals for the LED
	 * stripe showing the hydrogen soc */
	TIM2->CR1	&=~(3 << 5);	// Set PWM signal to edge-aligned mode
	TIM2->CR1	&=~(1 << 4);	// Counter is used as up-counter
	TIM2->CR1	|= (1 << 2);	// Only counter overflow will generate an interrupt

	/* The next two lines are only for DMA functionality */
	TIM2->CR2	|= (1 << 3);	// DMA requests sent when update event occurs
	TIM2->DIER	|= (1 << 8);	// Update DMA request enable

	TIM2->CCMR1	&=~(3 << 8);	// Set CH2 as output
	TIM2->CCMR1	|= (1 << 11);	// Set OC2PE bit, pre-load enabled, might be necessary to clear it!!!
	TIM2->CCMR1	&=~(7 << 12);	// Clear OC2M bits
	TIM2->CCMR1	|= (6 << 12);	// Set CH2 to PWM Mode 1

	TIM2->CCER	|= (1 << 4);	// Put CH2 signal on the corresponding pin (PA1)
	TIM2->CCER	&=~(1 << 5);	// Set CH2 polarity as active high

	TIM2->PSC = 5; //16999; 	// Values for correct LED stripe functionality
	TIM2->ARR = 9; //10000;	// Values for correct LED stripe functionality
	//TIM2->PSC = 47999;			// TIM2 clock period 100 µs for PSC = 4799
	//TIM2->ARR = 2000;			// TIM2 period = ARR * TIM2 clock period
	//TIM2->CCR1 = 0;
	TIM2->CCR2 = 0;

	/* The next two lines were commented out to test the DMA functionality */
	//TIM2->EGR	|= (1 << 0);	// Generate an update (UG bit)


	/* Configure TIM3 which generates the PWM signals for the LED
	 * stripe showing the battery soc */
	TIM3->CR1	&=~(3 << 5);	// Set PWM signal to edge-aligned mode
	TIM3->CR1	&=~(1 << 4);	// Counter is used as up-counter
	TIM3->CR1	|= (1 << 2);	// Only counter overflow will generate an interrupt

	/* The next two lines are only for DMA functionality */
	TIM3->CR2	|= (1 << 3);	// DMA requests sent when update event occurs
	TIM3->DIER	|= (1 << 8);	// Update DMA request enable

	//TIM3->DIER	|= (1 << 0);	// Enable update interrupt

	TIM3->CCMR1	&=~(3 << 8);	// Set CH2 as output
	TIM3->CCMR1	|= (1 << 11);	// Set OC2PE bit, pre-load enabled, might be necessary to clear it!!!
	TIM3->CCMR1	&=~(7 << 12);	// Clear OC2M bits
	TIM3->CCMR1	|= (6 << 12);	// Set CH2 to PWM Mode 1

	TIM3->CCER	|= (1 << 4);	// Put CH2 signal on the corresponding pin (PA0)
	TIM3->CCER	&=~(1 << 5);	// Set CH2 polarity as active high

	TIM3->PSC = 5; //16999; 	// Values for correct LED stripe functionality
	TIM3->ARR = 9; //10000;	// Values for correct LED stripe functionality
	//TIM2->PSC = 47999;			// TIM2 clock period 100 µs for PSC = 4799
	//TIM2->ARR = 2000;			// TIM2 period = ARR * TIM2 clock period
	TIM3->CCR2 = 0;

	//TIM3->EGR	|= (1 << 0);	// Generate an update (UG bit)


	// Configure TIM14 as a Systick Timer which executes its ISR every 1 ms
	// ====================================================================

	TIM14->CR1	&=~(1 << 4);	// Counter is used as upcounter
	TIM14->CR1	|= (1 << 2);	// Only counter overflow will generate an interrupt
	TIM14->DIER	|= (1 << 0);	// Enable update interrupt
	TIM14->PSC = 47;		// TIM2 clock period 1 ms for PSC = 47999
	TIM14->ARR = 1000;		// TIM2 period = ARR * TIM2 clock period
	/*
	 * Setting the UG bit in the event generation register is of
	 * crucial importance. By setting this bit, the triggering of
	 * an interrupt as soon enabling the timer (setting the CEN
	 * bit in the CR1 register) can be avoided. Of course the
	 * update interrupt flag (UIF bit in the SR register) must be
	 * cleared afterwards, so that an interrupt can be triggered
	 * in the code later.
	 */
	TIM14->EGR	|= (1 << 0);	// Generate an update (UG bit)
	TIM14->SR &=~(1 << 0);		// Clear interrupt flag UIF

	TIM14->CR1 |= (1 << 0);

	NVIC_SetPriority(TIM14_IRQn, 10);
	NVIC_EnableIRQ(TIM14_IRQn);

}


void DMA_Init(void) {
	RCC->AHBENR |= (1 << 0);	// Clock enable DMA

	/* DMA1 Channel2 is receiving its request from TIM2 update events */
	DMA1_Channel2->CPAR = (uint32_t) (&(TIM2->CCR2));
	DMA1_Channel2->CMAR = (uint32_t) (color_buffer_R);
	DMA1_Channel2->CNDTR = total_count_hyd + 2;
	DMA1_Channel2->CCR &=~(3 << 10);	// Set memory data size to eight bits
	DMA1_Channel2->CCR |= (2 << 8);		// Set peripheral data size to eight bits
	DMA1_Channel2->CCR |= (1 << 7);		// Enable memory increment mode
	DMA1_Channel2->CCR |= (1 << 4);		// Set data direction to read from memory
	DMA1_Channel2->CCR |= (1 << 1);		// Transfer complete interrupt enable
	DMA1_Channel2->CCR |= (1 << 0);		// Enable DMA channel 2

	/* DMA1 Channel3 is receiving its request from TIM3 update events */
	DMA1_Channel3->CPAR = (uint32_t) (&(TIM3->CCR2));
	DMA1_Channel3->CMAR = (uint32_t) (color_buffer_L);
	DMA1_Channel3->CNDTR = total_count_bat + 2;
	DMA1_Channel3->CCR &=~(3 << 10);	// Set memory data size to eight bits
	DMA1_Channel3->CCR |= (2 << 8);		// Set peripheral data size to eight bits
	DMA1_Channel3->CCR |= (1 << 7);		// Enable memory increment mode
	DMA1_Channel3->CCR |= (1 << 4);		// Set data direction to read from memory
	DMA1_Channel3->CCR |= (1 << 1);		// Transfer complete interrupt enable
	DMA1_Channel3->CCR |= (1 << 0);		// Enable DMA channel 3

	NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);
}


void USART2_Config(void)
{
	RCC->APB1ENR |= (1 << 17);	// Enable USART2 clock signal
	/* UART1 Settings:
	 * Baudrate = 115200
	 * Character length = 8 bit
	 * Stopbits = 1
	 * Parity = None */
	USART2->CR1 &=~((1 << 12) | (1 << 28));	// Character length 8 bits
	USART2->CR1 &=~(1 << 15); 				// Oversampling by 16
	// A baudrate of 115200 bps is set for HSI = 8 MHz (through
	// PLL, PCLK = 48 MHz)
	USART2->BRR = 0x1A0;		// Could also be 1A0, Baurate: 115200 bps
	USART2->CR2 &=~(3 << 12);	// One stop bit
	USART2->CR1 |= (1 << 3);	// Enable USART2 transmitter
	USART2->CR1 |= (1 << 0);	// Enable USART2
	USART2->CR1 |= (1 << 5);	// Enable USART2 RXNE interrupt
	USART2->CR1 |= (1 << 2);	// Enable USART2 receiver

	NVIC_SetPriority(USART2_IRQn, 15);
	NVIC_EnableIRQ(USART2_IRQn);
}


/**
  * @brief  System Clock Configuration
  *         The system Clock is configured as follow :
  *            System Clock source            = PLL (HSI)
  *            SYSCLK(Hz)                     = 48000000
  *            HCLK(Hz)                       = 48000000
  *            AHB Prescaler                  = 1
  *            APB1 Prescaler                 = 1
  *            HSI Frequency(Hz)              = 8000000
  *            PREDIV                         = 1
  *            PLLMUL                         = 6
  *            Flash Latency(WS)              = 1
  * @param  None
  * @retval None
  */
void SystemClock_Config(void)
{
//  RCC_ClkInitTypeDef RCC_ClkInitStruct;
//  RCC_OscInitTypeDef RCC_OscInitStruct;
//
//  /* No HSE Oscillator on Nucleo, Activate PLL with HSI as source */
//  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_NONE;
//  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
//  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
//  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
//  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL6;
//  if (HAL_RCC_OscConfig(&RCC_OscInitStruct)!= HAL_OK)
//  {
//    /* Initialization Error */
//    while(1);
//  }
//
//  /* Select PLL as system clock source and configure the HCLK, PCLK1 clocks dividers */
//  RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1);
//  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
//  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
//  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1)!= HAL_OK)
//  {
//    /* Initialization Error */
//    while(1);
//  }
	RCC->CR &=~(1 << 24);		// Disable PLL
	while((RCC->CR & (1 << 25)) != 0); // Wait until PLL is disabled
	RCC->CFGR &=~(3 << 15);		// Clear PLL input clock source bits
	RCC->CFGR |= (1 << 15);		// HSI/PREDIV selected as PLL input clock
	RCC->CFGR &=~(0xf << 18);	// Clear PLLMUL bits
	RCC->CFGR |= (4 << 18);		// PLL input clock x 6
	RCC->CR |= (1 << 24);		// Enable PLL
	while((RCC->CR & (1 << 25)) == 0);	// Wait until PLL is enabled
	RCC->CFGR &=~(3 << 0);		// Clear system clock switch bits
	RCC->CFGR |= (2 << 0);		// Select PLL as system clock
	while ((RCC->CFGR & (3 << 2)) != 0x00000008);
}
