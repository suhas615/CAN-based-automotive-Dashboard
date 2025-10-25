
#include <xc.h>
#include "ecu2_sensor.h"

unsigned int indicator_status()
{
    unsigned char key,pre_key;
    key = read_digital_keypad(STATE_CHANGE);
    if(key != ALL_RELEASED)
    {
        pre_key = key;
    }
    if(pre_key == SWITCH1)
    {
        return 1;
    }
    else if(pre_key == SWITCH3)
    {
        return 2;
    }
    else if(pre_key == SWITCH2)
    {
        return 3;
    }
}

unsigned int  rpm_val;

unsigned short get_rpm()
{
    rpm_val = read_adc(RPM_ADC_CHANNEL);

    rpm_val = ((((long long)rpm_val * 5500)/1023) + 1500);
    return rpm_val;
}