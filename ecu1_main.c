/*
 * File:   ecu1_main.c
 * Author: S Suhas
 *
 * Created on 10 May, 2025, 12:35 PM
 */

#include <xc.h>  
#include "ecu1_sensor.h"

extern unsigned char *gear[];
extern unsigned char can_payload[13];

void init_config()
{
    init_adc();
    init_clcd();
    init_matrix_keypad();
    init_can();
}

void main(void) 
{
    init_config();
    while(1)
    {
        clcd_print("SP GP ET",LINE1(0));
        speed = get_speed();
        can_payload[0] = (speed / 10) + '0';
        can_payload[1] = (speed % 10) + '0';
        can_payload[2] = '\0';
        can_transmit(SPEED_MSG_ID,2);
        __delay_us(100);

        gear_pos = get_gear_pos();
        can_payload[0] = gear[gear_pos][0];
        can_payload[1] = gear[gear_pos][1];
        can_payload[2] = '\0';
        can_transmit(GEAR_MSG_ID,2);
        __delay_us(100);

        engine_temp = get_engine_temp();
        can_payload[0] = (engine_temp / 10) + '0';
        can_payload[1] = (engine_temp % 10) + '0';
        can_payload[2] = '\0';
        can_transmit(ENG_TEMP_MSG_ID,2);
        __delay_us(100);
    }
}