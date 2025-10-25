
#ifndef ECU2_SENSOR_H
#define	ECU2_SENSOR_H

#include <stdint.h>
#include <xc.h>
#include "dkp.h"
#include "adc.h"
#include "can.h"
#include "clcd.h"
#include "msg_id.h"

#define RPM_ADC_CHANNEL 0x04

#define RIGHT_IND_ON() (PORTB = PORTB | 0xC0)
#define RIGHT_IND_OFF() (PORTB = PORTB & ~0xC0)
#define LEFT_IND_ON() (PORTB = PORTB | 0x03)
#define LEFT_IND_OFF() (PORTB = PORTB & ~0x03)

unsigned short get_rpm();
unsigned int indicator_status();

#endif	/* ECU2_SENSOR_H */