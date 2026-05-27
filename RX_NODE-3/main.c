	/* -------------------------- PROJECT - 2 -------------------------- */
	/* ---------------------- Body Control Module ---------------------- */
	
	/* -------------------------- RX NODE : 3 -------------------------- */
	
	#include<LPC21xx.h>
	#include"CAN.h"
	
	#define LED_2	(1 << 18)
	
	int main(void)
	{
		CAN_STD_FRAME F1;
			
		CAN_Init_FULL_CAN();  	/* Customized to ACCEPT only the MESSAGE ID '0x101' */

		IODIR0 = LED_2;
		
		IOSET0 = LED_2;
		
		while(1)
		{
			CAN_RX_FRAME(&F1);

			if(F1.BYTE_A == 0x000000BB)
				IOCLR0 = LED_2;						/* TURN ON the LED_2 */
			else if(F1.BYTE_A == 0x000000AA)
				IOSET0 = LED_2;						/* TURN OFF the LED_2 */
		}
	}
