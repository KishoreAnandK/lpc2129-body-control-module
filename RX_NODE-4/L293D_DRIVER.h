			/* Header File for interfacing a DC Motor to LPC2129 with the help of L293D Motor Driver IC */ 
			
	#ifndef __PERIPHERALS_H__
		
		typedef volatile unsigned char __uint8_t;
		typedef volatile unsigned short int __uint16_t;
		typedef volatile unsigned int __uint32_t;
		
		typedef volatile signed char __int8_t;
		typedef volatile signed short int __int16_t;
		typedef volatile signed int __int32_t;
		
		typedef volatile float __double32_t;
		typedef volatile double __double64_t;
		
	#endif		
	
/* -------- The DC Motor pins are connected to PORTS P0.22 and P0.23 respectively -------- */
	#define MOTOR_PIN_1		(1 << 22)
	#define MOTOR_PIN_2		(1 << 23)
/* --------------------------------------------------------------------------------------- */

/* --------------------------------------------------------------------------------------- */
	void DC_Motor_Init(void)
	{
		IODIR0 = MOTOR_PIN_1 | MOTOR_PIN_2;		/* SET both the MOTOR Pins as OUTPUTS */

		IOSET0 = MOTOR_PIN_1 | MOTOR_PIN_2;		/* Turn OFF the MOTOR */
	}
/* --------------------------------------------------------------------------------------- */
	
/* --------------------------------------------------------------------------------------- */
	void DC_Motor(__uint8_t STATUS)
	{
		if(STATUS == 1)
		{
			/* Turn ON the 'MOTOR PIN 1' and turn OFF the 'MOTOR PIN 2' to rotate the */
										/* DC MOTOR in 'Clockwise Direction' */
			
			IOSET0 = MOTOR_PIN_1;
			
			IOCLR0 = MOTOR_PIN_2;
		}
		else if(STATUS == 2)
		{
			/* Turn OFF the 'MOTOR PIN 1' and turn ON the 'MOTOR PIN 2' to rotate the */
								/* DC MOTOR in 'Counter - Clockwise Direction' */
			
			IOCLR0 = MOTOR_PIN_1;
			
			IOSET0 = MOTOR_PIN_2;
		}
		else
			IOSET0 = MOTOR_PIN_1 | MOTOR_PIN_2;		/* Turn OFF the MOTOR */
	}
/* --------------------------------------------------------------------------------------- */
