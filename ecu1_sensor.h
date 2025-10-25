
#ifndef ECU1_SENSOR_H
#define	ECU1_SENSOR_H

#include <stdint.h>
#include "mkp.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "clcd.h"

#define MAX_GEAR 6
#define SPEED_ADC_CHANNEL 0x04
#define ENG_TEMP_ADC_CHANNEL 0x06

#define GEAR_UP             MK_SW1
#define GEAR_DOWN           MK_SW2
#define COLLISION           MK_SW3

extern unsigned int speed,engine_temp;
extern unsigned char gear_pos;


uint16_t get_speed();
unsigned char get_gear_pos();
uint16_t get_engine_temp();

#endif	/* ECU1_SENSOR_H */