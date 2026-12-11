#include<LPC21xx.h>
#include"lcdproj.h"
#include"uart.h"

extern int adc,soil;
int manual_off=0;
int stop_target=60;
int pump_status=0,pump_start=0;
extern int threshold,shed1,shed2,runtime;
extern int auto_flag,manual_flag;
void irrigation(void)
{
	
                if(auto_flag==1)
                {													                         //SW1 is pressed (automatic)
                        CmdLCD(0x80);
                        sstrLCD("SOIL:");
                        intLCD(soil);
						            sstrLCD("% ");
						            CmdLCD(0x8A);
                        sstrLCD("T:");
                        intLCD(adc / 10);
                        sstrLCD(".");
                        intLCD(adc % 10); 
                        sstrLCD("C");



               if(((HOUR==shed1) || (HOUR==shed2) ) && (MIN==0) && (SEC==0))
                {
                 if(soil<threshold)              //adc and soil
                 {

                      if(pump_status==0)
                        {
                           IOSET0 = (1<<4);
                           pump_start = T0TC;
                           pump_status = 1;
										  
                            //LCD
                             CmdLCD(0xc1);
                             sstrLCD("AUTO PUMP:ON ");
												  	//UART
												  	UART0_TXTime(HOUR, MIN, SEC);
												  	UART0_TXString(" SCHEDULE MATCH | SOIL DRY | PUMP=ON\r\n");
                         }    
                  }
				  else
				  {
	                          			      	//UART
												  	UART0_TXTime(HOUR, MIN, SEC);
												  	UART0_TXString(" SCHEDULE MATCH | SOIL WET | PUMP=OFF\r\n");
				  }
               }
						  //else
						  //{
							  // CmdLCD(0xc1);
                // sstrLCD("AUTO PUMP:OFF ");
						 // }
               if(pump_status==1)
               {
                  if(((T0TC - pump_start) >= (runtime*1000) ) || (soil > stop_target) )            //adc soil
                   {
                        IOCLR0=1<<4;
                        pump_status = 0;
												 
										    //UART
                        UART0_TXTime(HOUR, MIN, SEC);
                        UART0_TXString(" TARGET REACHED | PUMP=OFF | ");
                        UART0_TXInt((T0TC-pump_start)/1000);
                        UART0_TXString("s\r\n");
                        //LCD
                        CmdLCD(0xc1);
                        sstrLCD("AUTO PUMP:OFF ");
                     } 
                 }

                }
								
								
                else if(manual_flag==1)
                {
                        //SW2 is pressed ( manual)
                        CmdLCD(0x81);
                        sstrLCD("MANUAL MODE");
                   if(pump_status==0)
                    {
                            IOSET0 = (1<<4);
                            pump_start = T0TC;
                            pump_status = 1;
								manual_off=0;
                              //LCD 
                              CmdLCD(0xc1);
                              sstrLCD("MANUAL PUMP:ON ");
                     }
                    if(pump_status==1)
                    {
                         if(((T0TC - pump_start) >= (runtime*1000) ) || (soil > stop_target) )
                           {
                             IOCLR0=1<<4;
														 
							manual_off=1;							 //LCD
                             CmdLCD(0xc1);
                             sstrLCD("MANUAL PUMP:OFF ");
                           }
                    }

                        //IOCLR0 = (1<<4);
                }
}
