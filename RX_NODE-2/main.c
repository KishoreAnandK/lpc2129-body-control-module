	/* -------------------------- PROJECT - 2 -------------------------- */
	/* ---------------------- Body Control Module ---------------------- */
	
	/* -------------------------- RX NODE : 2 -------------------------- */
	
	#include<LPC21xx.h>
	#include"CAN.h"
	
	#define LED_1	(1 << 17)
	
	int main(void)
	{
		CAN_STD_FRAME F1;
			
		CAN_Init_FULL_CAN();  	/* Customized to ACCEPT only the MESSAGE ID '0x100' */

		IODIR0 = LED_1;
		
		IOSET0 = LED_1;
		
		while(1)
		{
			CAN_RX_FRAME(&F1);

			if(F1.BYTE_A == 0x000000BB)
				IOCLR0 = LED_1;						/* TURN ON the LED_1 */
			else if(F1.BYTE_A == 0x000000AA)
				IOSET0 = LED_1;						/* TURN OFF the LED_1 */
		}
	}
