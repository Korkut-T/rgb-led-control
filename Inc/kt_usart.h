/*
 * kt_usart.h
 *
 *  Created on: Jan 11, 2026
 *      Author: korkut
 */

#ifndef KT_USART_H_
#define KT_USART_H_


#define USART_RX_BUFF_SIZE		10
#define DEBUG_TEXT_SIZE			3072
#define DEBUG_PRINT_SCREEN		(1 << 0)
#define DEBUG_CLEAR_SCREEN		(1 << 1)


void process_debug_input(void);
void kt_usart_handle(void);
void handle_debug_menu(void);
void print_debug_menu(void);
void usart_write(char* data);
void debug_write_unsigned_val(char *text, char *format, uint32_t val);

#endif /* KT_USART_H_ */
