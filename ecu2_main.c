/*
 * File:   ecu2_main.c
 * Author: S Suhas
 *
 * Created on 15 May, 2025, 10:15 AM
 */


#include <xc.h>
#include "ecu2_sensor.h"

unsigned char IS;
unsigned short  rpm;

void init_config() 
{
    init_adc();
    init_digital_keypad();
    init_can();
}

void main(void) 
{
    init_config();
    while (1) 
    {
        rpm = get_rpm();
        can_payload[0] = (rpm / 1000) + '0';
        can_payload[1] = ((rpm / 100) % 10) + '0';
        can_payload[2] = ((rpm / 10) % 10) + '0';
        can_payload[3] = (rpm % 10) + '0';
        can_payload[4] = '\0';
        can_transmit(RPM_MSG_ID, 4);
        __delay_us(100);
        
        IS = indicator_status();
        can_payload[0] = IS;
        can_payload[1] = '\0';
        can_transmit(INDICATOR_MSG_ID, 1);
        __delay_us(100);  
    }
}