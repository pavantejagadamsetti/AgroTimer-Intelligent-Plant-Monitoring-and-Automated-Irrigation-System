
#include<LPC21xx.h>
#include"delay.h"
#include"lcdproj.h"
#include"adc.h"
#include"interruptproj.h"
#include"rtc.h"
#include "keypadproj.h"
#include"gpio.h"
#include"menu.h"
#include"irrigation.h"
#include"uart.h"

#define auto_switch 18
#define manual_switch 19


void timer_init(void);


int auto_flag=0,manual_flag=0;
extern int menu_flag,emergency_flag;
extern int manual_off;

extern int pump_status;
int last_sample=0;
extern int threshold,shed1,shed2,runtime;
unsigned char key,r;
unsigned char d[10];
int count=0;

int dval;
float eAR;
int adc,soil;
//int stop_target=60;
char RTC_DAY_LUT[][4] = {"SUN","MON","TUE","WED", "THU","FRI","SAT"};
int main()
{

        InitLCD();
        init_adc();
        init_interrupts();
        RTC_Init();
        InitKeypad();
        timer_init();
		    init_uart();
        // sw1 - 0.18 active high
      
	      sensor_config();


        IODIR0|= 1<<4;
	                      //LCD
                        CmdLCD(0x80);  //line 2 pos 1
                        sstrLCD("   AGROTIMER");
                        CmdLCD(0xc0);
                        sstrLCD("  SELECT MODE");
	                      //UART
	                      UART0_TXString("AGROTIMER READY | ");
                        UART0_TXDateTime();
                        UART0_TXString("\r\n");
          

        while(1)
        {
                
                 if( (T0TC - last_sample) >= 5000)                         // change later to 5000
                 {
                     last_sample=T0TC;
									 
                     read_adc(2,&dval,&eAR); //Read temp ch2
                     adc=(int)(eAR*1000);
									 
                     read_adc(1,&dval,&eAR); //Read soil moisture ch1
                     soil=10.0f+(((3.18f-eAR)*90.0f)/(3.18f-1.00f));
									 
                     soil=(soil<0)?0:soil;
                     soil=(soil>100)?100:soil;
									 
									   //UART
								    	UART0_TXTime(HOUR, MIN, SEC);
                      UART0_TXString("SOIL=");
                      UART0_TXInt(soil);
                      UART0_TXString("% TEMP=");
                      UART0_TXInt(adc/10);
                      UART0_TX('.');
                      UART0_TXInt(adc%10);
                      UART0_TXString(" PUMP=");

					  if(manual_off==1)
					  {
					  //UART
							//	UART0_TXTime(HOUR, MIN, SEC);
								UART0_TXString("OFF\r\n");
					  }
                      else if(pump_status==1)
					  {
					  //LCD
					      if(manual_off==0)
						  {
                             CmdLCD(0xc1);
                             sstrLCD("AUTO PUMP:ON       ");
							}
                          UART0_TXString("ON");
						  UART0_TXString("\r\n");
                      }
					  else
					  {
					  if(manual_off==0)
						  {
                             CmdLCD(0xc1);
                             sstrLCD("AUTO PUMP:OFF       ");
							}
					        // CmdLCD(0xc1);
                           //  sstrLCD("AUTO PUMP:OFF       ");
                          UART0_TXString("OFF");

                      UART0_TXString("\r\n");
					   }
                  }
                if(((IOPIN0>>auto_switch)& 1 )==1)
                {
                        CmdLCD(0x01); //Clear the screen
                        auto_flag=1;
                        manual_flag=0;
						manual_off=0;
						            IOCLR0=(1<<4);
									      pump_status=0;
									
								      	//UART
								      	UART0_TXTime(HOUR, MIN, SEC);
								      	UART0_TXString("AUTO MODE UPDATED| PUMP=OFF\r\n");									


                }
                else if(((IOPIN0>>manual_switch)& 1 )==1)
                {
                        CmdLCD(0x01); //Clear the screen
                        auto_flag=0;
                        manual_flag=1;
                        pump_status=0;
						manual_off=0;
															
								      	//UART
								      	UART0_TXTime(HOUR, MIN, SEC);
								      	UART0_TXString(" MANUAL MODE UPDATED| PUMP=OFF\r\n");
                }
                
					    
								menu();

               
               if(emergency_flag==1)
                {

           

		              //LCD
                  CmdLCD(0x01); //Clear the screen
                  CmdLCD(0x80);
                  sstrLCD("EMERGENCY STOP!");
                  CmdLCD(0xc0);
                  sstrLCD("PUMP:OFF LATCHED");
               delay_s(2);
                  CmdLCD(0x01); //Clear the screen
									//UART
									//UART
                  UART0_TXTime(HOUR, MIN, SEC);
                  UART0_TXString(" EINT2 EMERGENCY STOP | PUMP=OFF | LATCHED\r\n");
			    pump_status=0;
                auto_flag=0;
                manual_flag=0;
                menu_flag=0;
                emergency_flag=0;
                }
								irrigation();
								
  }
}

