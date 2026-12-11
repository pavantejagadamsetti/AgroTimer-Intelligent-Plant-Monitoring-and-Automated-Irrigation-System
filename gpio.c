#include<LPC21xx.h>
#include"interruptproj.h"

void sensor_config(void)
{
//soil moisture pin 0.28 / ad0.1           //read_adc(1,&dval,&eAR);
    PINSEL1 &= ~(3<<(28-16)*2);
    PINSEL1 |= (1<<(28-16)*2);
    //lm35 pin 0.29 / ad0.2
    PINSEL1 &= ~(3<<(29-16)*2);
    PINSEL1 |= (1<<(29-16)*2);
}
void interrupt_config(void)
{
	      PINSEL0 &= ~((3<<sw3*2)| (3<<sw4*2));
        PINSEL0 |=(3<<sw3*2)|(3<<sw4*2);
}
void uart_config(void)
{
	      PINSEL0 &=~(0xf);
	      PINSEL0|=(1<<0)|(1<<2);
}
