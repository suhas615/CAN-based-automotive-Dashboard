/*
 * File:   main.c
 * Author: S Suhas
 *
 * Created on 23 May, 2025, 10:32 AM
 */

#include <xc.h>
#include "can.h"
#include "clcd.h"

void init_config(void)
{
    TRISB = 0x00;
    PORTB = 0x00;
	/* Initialize CLCD module */
	init_clcd();

	/* Initialize CAN module */
	init_can();

	/* Set buzzer as output */
    clcd_print("SP GP ET RPM IS",LINE1(0));
}

void main(void)
{    
	init_config();
	while (1)
	{
        if(can_receive()== 1)
        {
            if(can_payload[SIDH] == 0x01)//SP
            {
                clcd_putch(can_payload[D0], LINE2(0));
                clcd_putch(can_payload[D1], LINE2(1));
            }
            if(can_payload[SIDH] == 0x02)//GE
            {
                clcd_putch(can_payload[D0], LINE2(3));
                clcd_putch(can_payload[D1], LINE2(4));
            }
            if(can_payload[SIDH] == 0x03)//TEMP
            {
                clcd_putch(can_payload[D0], LINE2(6));
                clcd_putch(can_payload[D1], LINE2(7));
            }
            if(can_payload[SIDH] == 0x04) //rpm
            {
                clcd_putch(can_payload[D0], LINE2(9));
                clcd_putch(can_payload[D1], LINE2(10));
                clcd_putch(can_payload[D2], LINE2(11));
                clcd_putch(can_payload[D3], LINE2(12));
            }
            if(can_payload[SIDH] == 0x05) //indicator
            {
                if(can_payload[D0] == 1)
                {
                    clcd_putch('L',LINE2(14));
                    PORTB = 0x03;
                }
                else if(can_payload[D0] == 2)
                {
                    clcd_putch('R',LINE2(14));
                    PORTB = 0xC0;
                }
                else if(can_payload[D0] == 3)
                {
                    clcd_putch('O',LINE2(14));
                    PORTB = 0x00;
                }  
            }
        }
    }        
}