/*
 * kt_usart.c
 *
 *  Created on: Jan 11, 2026
 *      Author: korkut
 */


#include "main.h"

uint8_t debug_reg = 0;


uint8_t rx_index = 0;

char recv_buffer[USART_RX_BUFF_SIZE];
char debug_text[DEBUG_TEXT_SIZE];


uint32_t test_counter = 0;

extern uint16_t sys_run_counter_s;


// ************************
// * UART Output Handling *
// ************************

void kt_usart_handle(void) {

	char recv_byte;
	recv_byte = USART2->RDR;

	if(recv_byte == '\r') {
		process_debug_input();
		memset(recv_buffer, 0, sizeof(recv_buffer));
		rx_index = 0;
	}
	else {
		recv_buffer[rx_index] = recv_byte;
		//recv_buffer[rx_index] = '\0';
		//usart_write(recv_buffer);
		rx_index++;
	}
}


void process_debug_input(void) {

	char select_action = 0;

	select_action = recv_buffer[0];

	switch (select_action) {
		case '1':
			NVIC_SystemReset();
			break;
		case '2':
			debug_reg |= DEBUG_CLEAR_SCREEN;
			break;
		case '3':
			clean_LED_stripes();
			break;
		default:
			break;
	}
}


// ************************
// * UART Output Handling *
// ************************

void handle_debug_menu(void) {

	if (!(debug_reg & DEBUG_CLEAR_SCREEN)) {
		print_debug_menu();
	}
	else {
		sprintf(debug_text, "\033[2J\033[H");
		debug_reg &=~DEBUG_CLEAR_SCREEN;
	}
}


void print_debug_menu(void) {
	sprintf(debug_text, "\033[H");
	strcat(debug_text, "***************************\r\n");
	strcat(debug_text, "* RGB LED Control Program *\r\n");
	strcat(debug_text, "***************************\r\n\n");

	debug_write_unsigned_val("System up time / s: ", "%8lu", sys_run_counter_s);
	debug_write_unsigned_val("\ttest_counter:       ", "%8lu", test_counter);

	usart_write(debug_text);
}


void usart_write(char* data)
{
	int char_count = strlen(data);
	for(int i = 0; i < char_count; i++)
	{
		while(!(USART2->ISR & (1 << 7UL))); // Wait until TXE bit goes high indicating that transmit data register is empty
		USART2->TDR = data[i]; // Transfer data to transmit data register
	}
	while(!(USART2->ISR & (1 << 7UL)));
	USART2->TDR = '\n'; // Go to the next line with the cursor
	while(!(USART2->ISR & (1 << 7UL)));
	USART2->TDR = '\r'; // Go to the beginning of the line with the cursor
}


void debug_write_unsigned_val(char *text, char *format, uint32_t val) {
	char unsigned_val[9];

	strcat(debug_text, text);
	snprintf(unsigned_val, 9, format, val);
	strcat(debug_text, (char *)unsigned_val);
}
