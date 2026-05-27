	/* -------------------------- PROJECT - 2 -------------------------- */
	/* ---------------------- Body Control Module ---------------------- */
	
	/* -------------------------- RX NODE : 4 -------------------------- */
	
	#include<LPC21xx.h>
	#include"L293D_DRIVER.h"
	#include"CAN.h"
	
	int main(void)
	{
		CAN_STD_FRAME F1;
			
		CAN_Init_FULL_CAN();  	/* Customized to ACCEPT only the MESSAGE ID '0x102' */

		DC_Motor_Init();
		
		while(1)
		{
			CAN_RX_FRAME(&F1);

			if(F1.BYTE_A == 0x000000CC)
				DC_Motor(1);						/* ROTATE the MOTOR in 'CLOCK WISE DIRECTION' */
			else if(F1.BYTE_A == 0x000000BB)
				DC_Motor(2);						/* ROTATE the MOTOR in 'COUNTER - CLOCK WISE DIRECTION' */
			else if(F1.BYTE_A == 0x000000AA)
				DC_Motor(0);						/* TURN OFF the MOTOR */
		}
	}
