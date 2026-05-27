	/* -------------------------- PROJECT - 2 -------------------------- */
	/* ---------------------- Body Control Module ---------------------- */
	
	/* -------------------------- TX NODE : 1 -------------------------- */
	
	#define RELEASE 1

	#include<LPC21xx.h>
	#include"delay.h"
	#include"UART.h"
	#include"LCD_HD44780_4BIT.h"
	#include"CAN.h"
	#include"CAN_NODES.h"
	
	#define SWITCH_1	((IOPIN0 >> 14) & 1)
	#define SWITCH_2	((IOPIN0 >> 15) & 1)
	#define SWITCH_3	((IOPIN0 >> 16) & 1)

	void DISPLAY_PROJECT_TITLE(void)
	{
		LCD_CMD(0x82);
		LCD_PRINT_STRING("BODY");
		delay_ms(500);
	
		LCD_CMD(0x87);
		LCD_PRINT_STRING("CONTROL");
		delay_ms(500);
	
		LCD_CMD(0xC5);
		LCD_PRINT_STRING("MODULE");
		delay_ms(500);
	
		delay_ms(5000);
		
		LCD_CMD(0x01);

		LCD_CMD(0x83);
		LCD_PRINT_STRING("DASH-BOARD");
	}
	
	int main(void)
	{
		__uint8_t FLAG = 0;

		LCD_Init();
		
		CAN_Init_AF_OFF();
		
		UART0_Init_Polling();
		
		#if RELEASE
			DISPLAY_PROJECT_TITLE();
		#endif
		
		while(1)
		{
			if(SWITCH_1 == 0)
			{
				#if RELEASE
					delay_ms(100);					/* Switch Debouncing Delay */
				#endif
				
				NODE_2_TX();
				
				while(SWITCH_1 == 0);		/* WAIT until the switch is released */
			}
			else if(SWITCH_2 == 0)
			{
				#if RELEASE
					delay_ms(100);					/* Switch Debouncing Delay */
				#endif
				
				NODE_3_TX();
				
				while(SWITCH_2 == 0);		/* WAIT until the switch is released */
			}
			else if(SWITCH_3 == 0)
			{
				#if RELEASE
					delay_ms(100);					/* Switch Debouncing Delay */
				#endif
				
				if(FLAG == 0)
					NODE_4_TX(1);			/* For 'Clockwise' rotation */
				else
					NODE_4_TX(2);			/* For 'Counter-Clockwise' rotation */
				
				FLAG ^= 0x01;
				
				while(SWITCH_3 == 0);
			}
		}
	}
