/*
 * kt_hal.h
 *
 *  Created on: Jan 11, 2026
 *      Author: korkut
 */

#ifndef KT_HAL_H_
#define KT_HAL_H_


#define DEBUG_TICK	100


void kt_system_init(void);
void kt_main_loop(void);
void kt_tick_handler(void);


#endif /* KT_HAL_H_ */
