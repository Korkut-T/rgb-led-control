#ifndef LED_DRIVER_H_
#define LED_DRIVER_H_

void set_LED_color(uint8_t c_red, uint8_t c_green, uint8_t c_blue);
void get_LED_color(uint8_t stat_color);
void clean_LED_stripes(void);
void breathing_animation_LED(void);
void breathing_animation_LED_stripe(void);
void set_sys_stat_colors(void);
void set_sys_stat_colors_overlay1(void);
void set_sys_stat_colors_overlay2(void);
void set_stand_by(void);
void set_state_of_charge_bat(void);
void set_state_of_charge_hyd(void);
void get_state_of_charge_bat(void);
void get_state_of_charge_hyd(void);
void set_params(void);
void set_charging_state(void);
void set_state_of_charge_bat_tmp(void);
void set_state_of_charge_hyd_tmp(void);
void set_charging_animation_bat(uint8_t bar_color);
void set_charging_animation_hyd(uint8_t bar_color);

#endif
