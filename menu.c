#include<LPC21xx.h>
#include"uart.h"
#include"delay.h"
#include"lcdproj.h"
//#include"adc.h"
//#include"interruptproj.h"
#include"rtc.h"
#include"keypadproj.h"
#include"gpio.h"
#include"menu.h"
extern int menu_flag;
int threshold=35,shed1=6,shed2=18,runtime=120;

void menu(void)
{
	    unsigned char key,r;
			unsigned char d[10];
			int count=0;
                if(menu_flag==1)
                {
				       //UART
			   			UART0_TXTime(HOUR, MIN, SEC);
              UART0_TXString(" EINT1 CONFIG REQUEST | PUMP=OFF\r\n");

                         CmdLCD(0x01);
                        while((key = KeyScan())==0)
                        {
                        CmdLCD(0x80);  //line 2 pos 1
                        sstrLCD("1.RTC 2.SOIL");
                        CmdLCD(0xc0);  //line 2 pos 1
                        sstrLCD("3.SCHED 4.TIME");
                        }
                        CmdLCD(0x01); // clear lcd
                         while(KeyScan() != 0);
                         if(key=='D')
                         {
													       //UART
						                     UART0_TXTime(HOUR, MIN, SEC);
                                 UART0_TXString(" CONFIG EXIT | STANDBY\r\n");
                             menu_flag=0;
                         }
                else if(key=='1')
                {
                        // 1.rtc
                         count=0;
                         while(1)
                         {
                         CmdLCD(0x80);
                                sstrLCD("SET TIME HHMMSS");
                         while((r = KeyScan())==0);
                        if(r=='#')
                         {
                         while(KeyScan() != 0);
                         break;
                         }
                         if(r=='*')
                         {
                         CmdLCD(0xC0 + count-1);
                         charLCD(' ');

                         count--;
						 if(count<0)
						    count=0;
                          while(KeyScan() != 0);
                         continue;

                         }


            CmdLCD(0xC0 + count);
            charLCD(r);
            d[count]=r;
            while(KeyScan() != 0);
            delay_ms(50);

                                count++;
                        }
                          count=0;
                         CmdLCD(0x01); // clear the screen
                         HOUR = (d[0]-'0')*10 + (d[1]-'0');
                         MIN  = (d[2]-'0')*10 + (d[3]-'0');
                         SEC  = (d[4]-'0')*10 + (d[5]-'0');

						 //RTC
						 UART0_TXTime(HOUR, MIN, SEC);
                         UART0_TXString(" RTC UPDATED | ");
                         UART0_TXDateTime();
                         UART0_TXString("\r\n");
                           //menu_flag=0;
                 }
                else if(key=='2')
                {
                        //thresshold
                        count=0;
                         while(1)
                         {
                         CmdLCD(0x80);
                                sstrLCD("SET DRY LIMIT");
                         while((r = KeyScan())==0);
                        if(r=='#')
                         {
                         while(KeyScan() != 0);
                         break;
                         }
                         if(r=='*')
                         {
                         CmdLCD(0xC0 + count-1);
                         charLCD(' ');

                         count--;
						 if(count<0)
						    count=0;
                          while(KeyScan() != 0);
                         continue;

                         }
            CmdLCD(0xC0 + count);
            charLCD(r);
            d[count]=r;
            while(KeyScan() != 0);
            delay_ms(50);

                                count++;
                          }
                          count=0;
                        CmdLCD(0x01); // clear the screen
                          threshold= (d[0]-'0')*100 + (d[1]-'0')*10 + (d[2]-'0');
                          //menu_flag=0;
                }
                else if(key=='3')
                {
                        //      3 shed
                count=0;
                         while(1)
                         {
                         CmdLCD(0x80);
                                sstrLCD("SCHEDULE S1S2");
                         while((r = KeyScan())==0);
                        if(r=='#')
                         {
                         while(KeyScan() != 0);
                         break;
                 }
                         if(r=='*')
                         {
                         CmdLCD(0xC0 + count-1);
                         charLCD(' ');

                         count--;
						 if(count<0)
						    count=0;
                          while(KeyScan() != 0);
                         continue;

                         }
            CmdLCD(0xC0 + count);
            charLCD(r);
            d[count]=r;
            while(KeyScan() != 0);
            delay_ms(50);

                                count++;
                          }
                          count=0;
                        CmdLCD(0x01); // clear the screen
                          shed1= (d[0]-'0')*10 + (d[1]-'0');
                          shed2= (d[2]-'0')*10 + (d[3]-'0');
                          //menu_flag=0;
                }
                else if(key=='4')
                {
                        // 4 max run time
                                count=0;
                         while(1)
                         {                 CmdLCD(0x80);
                                sstrLCD("RUNTIME 000");
                         while((r = KeyScan())==0);
                         if(r=='#')
                         {
                         while(KeyScan() != 0);
                         break;
                         }
                         if(r=='*')
                         {
                         CmdLCD(0xC0 + count-1);
                         charLCD(' ');

                         count--;
						 if(count<0)
						    count=0;
                          while(KeyScan() != 0);
                         continue;

                         }
            CmdLCD(0xC0 + count);
            charLCD(r);
            d[count]=r;
            while(KeyScan() != 0);
            delay_ms(50);

                                count++;
                          }
                          count=0;
                        CmdLCD(0x01); // clear the screen
                          runtime= (d[0]-'0')*100 + (d[1]-'0')*10 + (d[2]-'0') ;
                          //menu_flag=0;
                }
                        //menu_flag=0;

                }
}
