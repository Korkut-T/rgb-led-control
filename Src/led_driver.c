#include "main.h"

extern void usart_write(char* data);
uint8_t color_buffer[24];
uint8_t color_buffer_L[N_LEDs_bat * 24];
uint8_t color_buffer_R[N_LEDs_hyd * 24];
uint8_t action = in_stand_by;//increasing_anim;
uint8_t anim_counter_bat = 0;
uint8_t anim_counter_hyd = 0;
uint8_t active_LEDs_bat = 0;
uint8_t active_LEDs_hyd = 0;
uint16_t soc_col_count_bat = 0;
uint16_t soc_col_count_hyd = 0;
uint8_t bat_is_charging = 1;
uint8_t hyd_is_charging = 1;
uint8_t charging_anim_counter_bat = 0;	// Is used during the charging and discharging animation of the battery LED stripe
uint8_t charging_anim_counter_hyd = 0;	// Is used during the charging and discharging animation of the hydrogen LED stripe
uint8_t animation_order = 0;
uint8_t waiting_five_seconds = 0;
uint8_t brightness = 100;
uint8_t brightness_incr = 1;
uint8_t bat_done = 0;
uint8_t hyd_done = 0;
uint8_t turn_off = 0;

extern uint8_t new_params_available;

extern char can_rx_msg[9];


void set_LED_color(uint8_t c_red, uint8_t c_green, uint8_t c_blue)
{
	uint8_t i;
	for(i = 0; i < 8; i++) {
		color_buffer[i] = ((c_green << i) & 0x80) ? WS28xx_1 : WS28xx_0;
		color_buffer[i + 8] = ((c_red << i) & 0x80) ? WS28xx_1 : WS28xx_0;
		color_buffer[i + 16] = ((c_blue << i) & 0x80) ? WS28xx_1 : WS28xx_0;
	}
}


void get_LED_color(uint8_t stat_color)
{
	switch(stat_color) {
		case WHITE:
			set_LED_color(100,100,100);
			break;
		case YELLOW:
			set_LED_color(255,255,0);
			break;
		case RED:
			set_LED_color(100,0,0);
			break;
		case BLUE_LIGHT:
			set_LED_color(0,210,255);
			break;
		case BLUE_DARK:
			set_LED_color(0,23,45);
			break;
		case GREEN_LIGHT:
			set_LED_color(0,200,0);
			break;
		case GREEN_DARK:
			set_LED_color(0,100,0);
			break;
		case VIOLET:
			set_LED_color(223,59,221);
			break;
		case LIGHT_OFF:
			set_LED_color(0,0,0);
			break;
		default:
			set_LED_color(0,0,0);
			break;
	}
}


void breathing_animation_LED(void) {

	/* Breathing animation for the LED ring of the power button */

	if (brightness_incr == 1) {
		TIM16->CCR1 = TIM16->CCR1 + 2;
		if (TIM16->CCR1 == 200) {
			brightness_incr = 0;
		}
	}
	else {
		TIM16->CCR1 = TIM16->CCR1 - 2;
		if (TIM16->CCR1 == 0) {
			brightness_incr = 1;
		}
	}
}

void breathing_animation_LED_stripe(void) {

	/* Breathing animation for the LED stripe(s) */

	set_LED_color(brightness,brightness,brightness);

	for(uint16_t i=0; i <= total_count_bat; i++) {
		color_buffer_L[i] = color_buffer[i % 24];
	}

	for(uint16_t i=0; i <= total_count_hyd; i++) {
		color_buffer_R[i] = color_buffer[i % 24];

	}
	if (brightness_incr == 1) {
		brightness+=1;
		if (brightness == 199) {
			brightness_incr = 0;
		}
	}
	else {
		brightness-=1;
		if (brightness == 9) {
			brightness_incr = 1;
		}
	}
}

/*
 * This function fills the array color_buffer_R[] with the system
 * status information.
 */
void set_sys_stat_colors(void)
{
	uint16_t i;

	for(i=0; i <= total_count_hyd; i++) {
		if (i < LED_Power_count_lo) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_Power_count_lo) && (i < LED_Power_count_up)) {
			if (i == LED_Power_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_Power_count_up) && (i < LED_Display_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}

		else if((i >= LED_Display_count_lo) && (i < LED_Display_count_up)) {
			if (i == LED_Display_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_Display_count_up) && (i < LED_Status_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_Status_count_lo) && (i < LED_Status_count_up)) {
			if (i == LED_Status_count_lo) {
				get_LED_color(YELLOW);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_Status_count_up) && (i < LED_Network_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_Network_count_lo) && (i < LED_Network_count_up)) {
			if (i == LED_Network_count_lo) {
				get_LED_color(WHITE);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_Network_count_up) && (i < LED_Internet_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_Internet_count_lo) && (i < LED_Internet_count_up)) {
			if (i == LED_Internet_count_lo) {
				get_LED_color(YELLOW);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_Internet_count_up) && (i < LED_PV_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_PV_count_lo) && (i < LED_PV_count_up)) {
			if (i == LED_PV_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_PV_count_up) && (i < LED_Water_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_Water_count_lo) && (i < LED_Water_count_up)) {
			if (i == LED_PV_count_lo) {
				get_LED_color(YELLOW);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_Water_count_up) && (i < LED_Heating_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_Heating_count_lo) && (i < LED_Heating_count_up)) {
			if (i == LED_Heating_count_lo) {
				get_LED_color(RED);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if ((i >= LED_Heating_count_up) && (i < LED_Air_count_lo)) {
			color_buffer_R[i] = WS28xx_0;
		}
		else if((i >= LED_Air_count_lo) && (i < LED_Air_count_up)) {
			if (i == LED_Air_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Air_count_up) && (i <= total_count_hyd)) {
			color_buffer_R[i] = WS28xx_0;
		}
	}
}


/*
 * This function fills the array color_buffer_R[] with the system
 * status information overlaying the status of charge and the
 * charging or discharging animation.
 */
void set_sys_stat_colors_overlay1(void)
{
	uint16_t i;

	for(i=0; i <= total_count_hyd; i++) {
//		if((i >= LED_Power_count_lo) && (i < LED_Power_count_up)) {
//			if (i == LED_Power_count_lo) {
//				get_LED_color(GREEN_DARK);
//			}
//			color_buffer_R[i] = color_buffer[i % 24];
//		}
//		if((i >= LED_Display_count_lo) && (i < LED_Display_count_up)) {
//			if (i == LED_Display_count_lo) {
//				get_LED_color(GREEN_DARK);
//			}
//			color_buffer_R[i] = color_buffer[i % 24];
//		}
		if((i >= LED_Status_count_lo) && (i < LED_Status_count_up)) {
			if (i == LED_Status_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Network_count_lo) && (i < LED_Network_count_up)) {
			if (i == LED_Network_count_lo) {
				get_LED_color(WHITE);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Internet_count_lo) && (i < LED_Internet_count_up)) {
			if (i == LED_Internet_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_PV_count_lo) && (i < LED_PV_count_up)) {
			if (i == LED_PV_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Water_count_lo) && (i < LED_Water_count_up)) {
			if (i == LED_PV_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Heating_count_lo) && (i < LED_Heating_count_up)) {
			if (i == LED_Heating_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Air_count_lo) && (i < LED_Air_count_up)) {
			if (i == LED_Air_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
	}
}


void set_sys_stat_colors_overlay2(void)
{
	uint16_t i;

	for(i=0; i <= total_count_hyd; i++) {
//		if((i >= LED_Power_count_lo) && (i < LED_Power_count_up)) {
//			if (i == LED_Power_count_lo) {
//				get_LED_color(GREEN_DARK);
//			}
//			color_buffer_R[i] = color_buffer[i % 24];
//		}
//		if((i >= LED_Display_count_lo) && (i < LED_Display_count_up)) {
//			if (i == LED_Display_count_lo) {
//				get_LED_color(GREEN_DARK);
//			}
//			color_buffer_R[i] = color_buffer[i % 24];
//		}
		if((i >= LED_Status_count_lo) && (i < LED_Status_count_up)) {
			if (i == LED_Status_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Network_count_lo) && (i < LED_Network_count_up)) {
			if (i == LED_Network_count_lo) {
				get_LED_color(WHITE);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Internet_count_lo) && (i < LED_Internet_count_up)) {
			if (i == LED_Internet_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_PV_count_lo) && (i < LED_PV_count_up)) {
			if (i == LED_PV_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Water_count_lo) && (i < LED_Water_count_up)) {
			if (i == LED_PV_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Heating_count_lo) && (i < LED_Heating_count_up)) {
			if (i == LED_Heating_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
		else if((i >= LED_Air_count_lo) && (i < LED_Air_count_up)) {
			if (i == LED_Air_count_lo) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
		}
	}
}


void set_stand_by(void) {
	get_LED_color(WHITE);

	for(uint16_t i=0; i <= total_count_bat; i++) {
		color_buffer_L[i] = color_buffer[i % 24];
	}

	for(uint16_t i=0; i <= total_count_hyd; i++) {
		color_buffer_R[i] = color_buffer[i % 24];
	}
}

/*
 * This function fills the array color_buffer_R[] with the status
 * of charge.
 */
void set_state_of_charge_bat(void) {
	/*
	 * The next line calculates how many times the timer
	 * interrupt must be executed / how many PWM signals are
	 * required in order to send all RGB data for all LEDs.
	 */
	soc_col_count_bat = 24 * active_LEDs_bat - 1;

	for(uint16_t i=0; i <= total_count_bat; i++) {
		if (i <= soc_col_count_bat) {
			if (i == 0) {
				get_LED_color(GREEN_DARK);
			}
			color_buffer_L[i] = color_buffer[i % 24];
			if (i == soc_col_count_bat) {
				get_LED_color(LIGHT_OFF);
			}
		}
		else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
			color_buffer_L[i] = color_buffer[i % 24];
		}
	}
}


void set_state_of_charge_hyd(void) {
	soc_col_count_hyd = 24 * active_LEDs_hyd - 1;

	for(uint16_t i=0; i <= total_count_hyd; i++) {
		if (i <= soc_col_count_hyd) {
			if (i == 0) {
				get_LED_color(BLUE_DARK);
			}
			color_buffer_R[i] = color_buffer[i % 24];
			if (i == soc_col_count_hyd) {
				get_LED_color(LIGHT_OFF);
			}
		}
		else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
			color_buffer_R[i] = color_buffer[i % 24];
		}
	}
}


void get_state_of_charge_bat(void) {
	uint8_t soc_bat = 60;
	active_LEDs_bat = (soc_bat * N_LEDs_bat) / 100;	// Number of LEDs to light up
}


void get_state_of_charge_hyd(void) {
	uint8_t soc_hyd = 80;
	active_LEDs_hyd = (soc_hyd * N_LEDs_hyd) / 100;	// Number of LEDs to light up
}


void set_params(void) {
	if (can_rx_msg[0] == 0x48) {
		hyd_is_charging = 0;
	}
}


void set_charging_state(void) {
	//bat_is_charging = 2;
	bat_is_charging = 1;
	charging_anim_counter_bat = 0;
	//bat_is_charging = 0;
	//charging_anim_counter_bat = active_LEDs_bat + 3;
	//hyd_is_charging = 2;
	hyd_is_charging = 1;
	charging_anim_counter_hyd = 0;
	//hyd_is_charging = 0;
	//charging_anim_counter_hyd = active_LEDs_hyd + 3;
}


void set_state_of_charge_bat_tmp(void) {
	soc_col_count_bat = 24 * anim_counter_bat - 1;

	if (anim_counter_bat != 0) {
		for(uint16_t i=0; i <= total_count_bat; i++) {
			if (i <= soc_col_count_bat) {
				if (i == 0) {
					get_LED_color(GREEN_DARK);
				}
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == soc_col_count_bat) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
				color_buffer_L[i] = color_buffer[i % 24];
			}
		}
	}
	else {
		get_LED_color(LIGHT_OFF);
		for(uint16_t i=0; i <= total_count_bat; i++) {
			color_buffer_L[i] = color_buffer[i % 24];
		}
	}
}


void set_state_of_charge_hyd_tmp(void) {
	soc_col_count_hyd = 24 * anim_counter_hyd - 1;

	if (anim_counter_hyd != 0) {
		for(uint16_t i = 0; i <= total_count_hyd; i++) {
			if (i <= soc_col_count_hyd) {
				if (i == 0) {
					get_LED_color(BLUE_DARK);
				}
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == soc_col_count_hyd) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
				color_buffer_R[i] = color_buffer[i % 24];
			}
		}
	}
	else {
		get_LED_color(LIGHT_OFF);
		for(uint16_t i = 0; i <= total_count_hyd; i++) {
			color_buffer_R[i] = color_buffer[i % 24];
		}
	}
}


// Charging animation takes place outside of the soc bar
void set_charging_animation_bat(uint8_t bar_color) {

	//active_LEDs_hyd = 4;
	uint16_t start_counter = 24 * (active_LEDs_bat);

	// Special case 1, 2, and 3
	if (charging_anim_counter_bat < 3) {
		uint8_t delta_count = (24 * (charging_anim_counter_bat + 1)) - 1;
		for (uint16_t i = start_counter; i <= total_count_bat; i++) {
			if ((i >= start_counter) && (i <= (start_counter + delta_count))) {
				if (i == start_counter) {
					get_LED_color(bar_color);
				}
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == (start_counter + delta_count)) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > (start_counter + delta_count)) && (i <= total_count_bat)) {
				color_buffer_L[i] = color_buffer[i % 24];
			}
		}
		if (bat_is_charging == 1) {
			charging_anim_counter_bat++;
		}
		else {
			charging_anim_counter_bat = N_LEDs_bat - active_LEDs_bat + 1;
		}
	}

	/* Normal case - used for charging and discharging */
	else if ((charging_anim_counter_bat > 2) && (charging_anim_counter_bat <= (N_LEDs_bat - active_LEDs_bat - 2))) {
		uint16_t limit1 = start_counter + (24 * (charging_anim_counter_bat - 2)) - 1;
		uint16_t limit2 = start_counter + (24 * (charging_anim_counter_bat + 1)) - 1;
		for (uint16_t i = start_counter; i <= total_count_bat; i++) {
			if (i <= limit1) {
				if (i == start_counter) {
					get_LED_color(LIGHT_OFF);
				}
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == limit1) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit1) && (i <= limit2)) {
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == limit2) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > limit2) && (i <= total_count_bat)) {
				color_buffer_L[i] = color_buffer[i % 24];
			}
		}
		if (bat_is_charging == 1) {
			charging_anim_counter_bat++;
		}
		else {
			charging_anim_counter_bat--;
		}
	}

	// Special case 4 (only last three LEDs are on)
	else if (charging_anim_counter_bat == (N_LEDs_bat - active_LEDs_bat - 1)) {
		uint16_t limit = 24 * (N_LEDs_bat - 3) - 1;
		for (uint16_t i = start_counter; i <= total_count_bat; i++) {
			if (i <= limit) {
				if (i == start_counter) {
					get_LED_color(LIGHT_OFF);
				}
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == limit) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit) && (i <= total_count_bat)) {
				color_buffer_L[i] = color_buffer[i % 24];
			}
		}
		if (bat_is_charging == 1) {
			charging_anim_counter_bat++;
		}
		else {
			charging_anim_counter_bat--;
		}
	}

	// Special case 5 and 6
	else if ((charging_anim_counter_bat == (N_LEDs_bat - active_LEDs_bat)) || (charging_anim_counter_bat == (N_LEDs_bat - active_LEDs_bat + 1))) {
		// Expression evaluate the numbers 1 for first run and 2 for second run
		uint16_t limit1 = start_counter + 24 * (charging_anim_counter_bat - (N_LEDs_bat - active_LEDs_bat) + 1) - 1;
		uint16_t limit2 = 24 * (N_LEDs_bat + (charging_anim_counter_bat - (N_LEDs_bat - active_LEDs_bat)) - 2) - 1;
		for (uint16_t i = start_counter; i <= total_count_bat; i++) {
			if (i <= limit1) {
				if (i == start_counter) {
					get_LED_color(bar_color);
				}
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == limit1) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > limit1) && (i <= limit2)) {
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == limit2) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit2) && (i <= total_count_bat)) {
				color_buffer_L[i] = color_buffer[i % 24];
			}
		}
		if (bat_is_charging == 1){
			if (charging_anim_counter_bat == (N_LEDs_bat - active_LEDs_bat + 1)) {
				charging_anim_counter_bat = 2;
			}
			else {
				charging_anim_counter_bat++;
			}
		}
		else {
			charging_anim_counter_bat--;
		}
	}

	// Special case 7 and 8
	else if ((charging_anim_counter_bat == ((N_LEDs_bat - active_LEDs_bat) + 3)) || (charging_anim_counter_bat == (N_LEDs_bat - active_LEDs_bat + 2))) {
		uint16_t limit = 24 * (N_LEDs_bat - (4 - (charging_anim_counter_bat - (N_LEDs_bat - active_LEDs_bat)))) - 1;
		for (uint16_t i = start_counter; i <= total_count_bat; i++) {
			if (i <= limit) {
				if (i == start_counter) {
					get_LED_color(LIGHT_OFF);
				}
				color_buffer_L[i] = color_buffer[i % 24];
				if (i == limit) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit) && (i <=total_count_bat)) {
				color_buffer_L[i] = color_buffer[i % 24];
			}
		}
		if (charging_anim_counter_bat == (N_LEDs_bat - active_LEDs_bat + 2)) {
			charging_anim_counter_bat = (N_LEDs_bat - active_LEDs_bat - 1);
		}
		else {
			charging_anim_counter_bat--;
		}
	}
}


// Charging animation takes place outside of the soc bar
void set_charging_animation_hyd(uint8_t bar_color) {

	//active_LEDs_hyd = 4;
	uint16_t start_counter = 24 * (active_LEDs_hyd);

	// Special case 1, 2, and 3
	if (charging_anim_counter_hyd < 3) {
		uint8_t delta_count = (24 * (charging_anim_counter_hyd + 1)) - 1;
		for (uint16_t i = start_counter; i <= total_count_hyd; i++) {
			if ((i >= start_counter) && (i <= (start_counter + delta_count))) {
				if (i == start_counter) {
					get_LED_color(bar_color);
				}
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == (start_counter + delta_count)) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > (start_counter + delta_count)) && (i <= total_count_hyd)) {
				color_buffer_R[i] = color_buffer[i % 24];
			}
		}
		if (hyd_is_charging == 1) {
			charging_anim_counter_hyd++;
		}
		else {
			charging_anim_counter_hyd = N_LEDs_hyd - active_LEDs_hyd + 1;
		}
	}

	/* Normal case - used for charging and discharging */
	else if ((charging_anim_counter_hyd > 2) && (charging_anim_counter_hyd <= (N_LEDs_hyd - active_LEDs_hyd - 2))) {
		uint16_t limit1 = start_counter + (24 * (charging_anim_counter_hyd - 2)) - 1;
		uint16_t limit2 = start_counter + (24 * (charging_anim_counter_hyd + 1)) - 1;
		for (uint16_t i = start_counter; i <= total_count_hyd; i++) {
			if (i <= limit1) {
				if (i == start_counter) {
					get_LED_color(LIGHT_OFF);
				}
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == limit1) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit1) && (i <= limit2)) {
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == limit2) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > limit2) && (i <= total_count_hyd)) {
				color_buffer_R[i] = color_buffer[i % 24];
			}
		}
		if (hyd_is_charging == 1) {
			charging_anim_counter_hyd++;
		}
		else {
			charging_anim_counter_hyd--;
		}
	}

	// Special case 4 (only last three LEDs are on)
	else if (charging_anim_counter_hyd == (N_LEDs_hyd - active_LEDs_hyd - 1)) {
		uint16_t limit = 24 * (N_LEDs_hyd - 3) - 1;
		for (uint16_t i = start_counter; i <= total_count_hyd; i++) {
			if (i <= limit) {
				if (i == start_counter) {
					get_LED_color(LIGHT_OFF);
				}
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == limit) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit) && (i <= total_count_hyd)) {
				color_buffer_R[i] = color_buffer[i % 24];
			}
		}
		if (hyd_is_charging == 1) {
			charging_anim_counter_hyd++;
		}
		else {
			charging_anim_counter_hyd--;
		}
	}

	// Special case 5 and 6
	else if ((charging_anim_counter_hyd == (N_LEDs_hyd - active_LEDs_hyd)) || (charging_anim_counter_hyd == (N_LEDs_hyd - active_LEDs_hyd + 1))) {
		// Expression evaluate the numbers 1 for first run and 2 for second run
		uint16_t limit1 = start_counter + 24 * (charging_anim_counter_hyd - (N_LEDs_hyd - active_LEDs_hyd) + 1) - 1;
		uint16_t limit2 = 24 * (N_LEDs_hyd + (charging_anim_counter_hyd - (N_LEDs_hyd - active_LEDs_hyd)) - 2) - 1;
		for (uint16_t i = start_counter; i <= total_count_hyd; i++) {
			if (i <= limit1) {
				if (i == start_counter) {
					get_LED_color(bar_color);
				}
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == limit1) {
					get_LED_color(LIGHT_OFF);
				}
			}
			else if ((i > limit1) && (i <= limit2)) {
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == limit2) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit2) && (i <= total_count_hyd)) {
				color_buffer_R[i] = color_buffer[i % 24];
			}
		}
		if (hyd_is_charging == 1){
			if (charging_anim_counter_hyd == (N_LEDs_hyd - active_LEDs_hyd + 1)) {
				charging_anim_counter_hyd = 2;
			}
			else {
				charging_anim_counter_hyd++;
			}
		}
		else {
			charging_anim_counter_hyd--;
		}
	}

	// Special case 7 and 8
	else if ((charging_anim_counter_hyd == ((N_LEDs_hyd - active_LEDs_hyd) + 3)) || (charging_anim_counter_hyd == (N_LEDs_hyd - active_LEDs_hyd + 2))) {
		uint16_t limit = 24 * (N_LEDs_hyd - (4 - (charging_anim_counter_hyd - (N_LEDs_hyd - active_LEDs_hyd)))) - 1;
		for (uint16_t i = start_counter; i <= total_count_hyd; i++) {
			if (i <= limit) {
				if (i == start_counter) {
					get_LED_color(LIGHT_OFF);
				}
				color_buffer_R[i] = color_buffer[i % 24];
				if (i == limit) {
					get_LED_color(bar_color);
				}
			}
			else if ((i > limit) && (i <=total_count_hyd)) {
				color_buffer_R[i] = color_buffer[i % 24];
			}
		}
		if (charging_anim_counter_hyd == (N_LEDs_hyd - active_LEDs_hyd + 2)) {
			charging_anim_counter_hyd = (N_LEDs_hyd - active_LEDs_hyd - 1);
		}
		else {
			charging_anim_counter_hyd--;
		}
	}
}


//// Charging animation takes place inside of the soc bar
//
//void set_charging_animation_bat(void) {
//	/* Special case 1 */
//	if (charging_anim_counter_bat == 0) {
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= 23) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_L[i] = color_buffer[i];
//				if (i == 23) {
//					get_LED_color(GREEN_DARK);
//				}
//			}
//			else if ((i > 23) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_bat++;
//	}
//	/* Special case 2 */
//	else if (charging_anim_counter_bat == 1) {
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= 47) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == 47) {
//					get_LED_color(GREEN_DARK);
//				}
//			}
//			else if ((i > 47) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_bat++;
//	}
//	/* Special case 3 */
//	else if (charging_anim_counter_bat == 2) {
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= 71) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == 71) {
//					get_LED_color(GREEN_DARK);
//				}
//			}
//			else if ((i > 71) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//			}
//		}
//		if (bat_is_charging == 1) {
//			charging_anim_counter_bat++;
//		}
//		else {
//			charging_anim_counter_bat = active_LEDs_bat + 1;
//		}
//	}
//	/* Normal case - used for charging and discharging */
//	else if ((charging_anim_counter_bat > 2) && (charging_anim_counter_bat <= (active_LEDs_bat - 1))) {
//		uint16_t limit1 = (24 * (charging_anim_counter_bat - 2)) - 1;
//		uint16_t limit2 = (24 * (charging_anim_counter_bat + 1)) - 1;
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= limit1) {
//				if (i == 0) {
//					get_LED_color(GREEN_DARK);
//				}
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == limit1) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > limit1) && (i <= limit2)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == limit2) {
//					get_LED_color(GREEN_DARK);
//				}
//			}
//			else if ((i > limit2) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//		}
//		if (bat_is_charging == 1) {
//			charging_anim_counter_bat++;
//		}
//		else {
//			charging_anim_counter_bat--;
//		}
//	}
//	/* Special case 4 - charging_anim_counter_bat == active_LEDs_bat */
//	/* Used for charging and discharging */
//	else if (charging_anim_counter_bat == active_LEDs_bat) {
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= 23) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_L[i] = color_buffer[i];
//				if (i == 23) {
//					get_LED_color(GREEN_DARK);
//				}
//			}
//			else if ((i > 23) && (i <= soc_col_count_bat - 48)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat - 48) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_bat - 48) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//			}
//		}
//		if (bat_is_charging == 1) {
//			charging_anim_counter_bat++;
//		}
//		else {
//			charging_anim_counter_bat--;
//		}
//	}
//	/* Special case 5 - charging_anim_counter_bat == active_LEDs_bat + 1 */
//	/* Used for charging and discharging */
//	else if(charging_anim_counter_bat == (active_LEDs_bat + 1)) {
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= 47) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == 47) {
//					get_LED_color(GREEN_DARK);
//				}
//			}
//			else if ((i > 47) && (i <= soc_col_count_bat - 24)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat - 24) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_bat - 24) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//			}
//		}
//		if (bat_is_charging == 1) {
//			charging_anim_counter_bat = 2;
//		}
//		else {
//			charging_anim_counter_bat = active_LEDs_bat;
//		}
//	}
//	/* Special case 6 - Starting state of discharging  */
//	else if ((charging_anim_counter_bat == active_LEDs_bat + 3) && (bat_is_charging == 0)) {
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= soc_col_count_bat - 24) {
//				if (i == 0) {
//					get_LED_color(GREEN_DARK);
//				}
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat - 24) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_bat - 24) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_bat--;
//	}
//	/* Special case 7 - Second state of discharging */
//	else if ((charging_anim_counter_bat == active_LEDs_bat + 2) && (bat_is_charging == 0)) {
//		for (uint16_t i = 0; i <= total_count_bat; i++) {
//			if (i <= soc_col_count_bat - 48) {
//				if (i == 0) {
//					get_LED_color(GREEN_DARK);
//				}
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat - 48) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_bat - 48) && (i <= soc_col_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//				if (i == soc_col_count_bat) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_bat) && (i <= total_count_bat)) {
//				color_buffer_L[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_bat = active_LEDs_bat - 1;
//	}
//}


//// Charging animation takes place inside of the soc bar
//void set_charging_animation_hyd(void) {
//
//	uint16_t start_counter = 24 * active_LEDs_hyd;
//
//	/* Special case 1 */
//	if (charging_anim_counter_hyd == 0) {
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= 23) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_R[i] = color_buffer[i];
//				if (i == 23) {
//					get_LED_color(BLUE_DARK);
//				}
//			}
//			else if ((i > 23) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_hyd++;
//	}
//	/* Special case 2 */
//	else if (charging_anim_counter_hyd == 1) {
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= 47) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == 47) {
//					get_LED_color(BLUE_DARK);
//				}
//			}
//			else if ((i > 47) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_hyd++;
//	}
//	/* Special case 3 */
//	else if (charging_anim_counter_hyd == 2) {
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= 71) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == 71) {
//					get_LED_color(BLUE_DARK);
//				}
//			}
//			else if ((i > 71) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//			}
//		}
//		if (hyd_is_charging == 1) {
//			charging_anim_counter_hyd++;
//		}
//		else {
//			charging_anim_counter_hyd = active_LEDs_hyd + 1;
//		}
//	}
//	/* Normal case - used for charging and discharging */
//	else if ((charging_anim_counter_hyd > 2) && (charging_anim_counter_hyd <= (active_LEDs_hyd - 1))) {
//		uint16_t limit1 = (24 * (charging_anim_counter_hyd - 2)) - 1;
//		uint16_t limit2 = (24 * (charging_anim_counter_hyd + 1)) - 1;
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= limit1) {
//				if (i == 0) {
//					get_LED_color(BLUE_DARK);
//				}
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == limit1) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > limit1) && (i <= limit2)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == limit2) {
//					get_LED_color(BLUE_DARK);
//				}
//			}
//			else if ((i > limit2) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//		}
//		if (hyd_is_charging == 1) {
//			charging_anim_counter_hyd++;
//		}
//		else {
//			charging_anim_counter_hyd--;
//		}
//	}
//	/* Special case 4 - charging_anim_counter_hyd == active_LEDs_hyd */
//	/* Used for charging and discharging */
//	else if (charging_anim_counter_hyd == active_LEDs_hyd) {
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= 23) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_R[i] = color_buffer[i];
//				if (i == 23) {
//					get_LED_color(BLUE_DARK);
//				}
//			}
//			else if ((i > 23) && (i <= soc_col_count_hyd - 48)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd - 48) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_hyd - 48) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//			}
//		}
//		if (hyd_is_charging == 1) {
//			charging_anim_counter_hyd++;
//		}
//		else {
//			charging_anim_counter_hyd--;
//		}
//	}
//	/* Special case 5 - charging_anim_counter_hyd == active_LEDs_hyd + 1 */
//	/* Used for charging and discharging */
//	else if(charging_anim_counter_hyd == (active_LEDs_hyd + 1)) {
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= 47) {
//				if (i == 0) {
//					get_LED_color(VIOLET);
//				}
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == 47) {
//					get_LED_color(BLUE_DARK);
//				}
//			}
//			else if ((i > 47) && (i <= soc_col_count_hyd - 24)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd - 24) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_hyd - 24) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//			}
//		}
//		if (hyd_is_charging == 1) {
//			charging_anim_counter_hyd = 2;
//		}
//		else {
//			charging_anim_counter_hyd = active_LEDs_hyd;
//		}
//	}
//	/* Special case 6 - Starting state of discharging  */
//	else if ((charging_anim_counter_hyd == active_LEDs_hyd + 3) && (hyd_is_charging == 0)) {
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= soc_col_count_hyd - 24) {
//				if (i == 0) {
//					get_LED_color(BLUE_DARK);
//				}
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd - 24) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_hyd - 24) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_hyd--;
//	}
//	/* Special case 7 - Second state of discharging */
//	else if ((charging_anim_counter_hyd == active_LEDs_hyd + 2) && (hyd_is_charging == 0)) {
//		for (uint16_t i = 0; i <= total_count_hyd; i++) {
//			if (i <= soc_col_count_hyd - 48) {
//				if (i == 0) {
//					get_LED_color(BLUE_DARK);
//				}
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd - 48) {
//					get_LED_color(VIOLET);
//				}
//			}
//			else if ((i > soc_col_count_hyd - 48) && (i <= soc_col_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//				if (i == soc_col_count_hyd) {
//					get_LED_color(LIGHT_OFF);
//				}
//			}
//			else if ((i > soc_col_count_hyd) && (i <= total_count_hyd)) {
//				color_buffer_R[i] = color_buffer[i % 24];
//			}
//		}
//		charging_anim_counter_hyd = active_LEDs_hyd - 1;
//	}
//}


void clean_LED_stripes(void) {
	set_LED_color(0, 0, 0);

	for(uint16_t i=0; i <= total_count_bat; i++) {
		color_buffer_L[i] = color_buffer[i % 24];
	}

	for(uint16_t i=0; i <= total_count_hyd; i++) {
		color_buffer_R[i] = color_buffer[i % 24];

	}
	TIM2->CR1 |= (1 << 0);	// Enable TIM2
	TIM3->CR1 |= (1 << 0);	// Enable TIM3
}

