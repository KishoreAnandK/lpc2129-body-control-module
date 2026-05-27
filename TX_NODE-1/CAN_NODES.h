						/* ------- Header File for inclusion of various CAN Nodes and their functions ------- */
	
/* ------------------------------------------------------------------------------------- */
	void NODE_2_TX(void)
	{
		__uint8_t i = 11;
		
		CAN_STD_FRAME FR_1, FR_2;
		
		/* ------------ CAN FRAME for NODE-2 (LED_1 ON) ------------ */		
			FR_1.MSG_ID = 0x100;
			FR_1.RTR = 0;
			FR_1.DLC = 0x01;
			FR_1.BYTE_A = 0x000000BB;		/* LED_1 ON */
			FR_1.BYTE_B = 0x00000000;
		/* --------------------------------------------------------- */
			
		/* ------------ CAN FRAME for NODE-3 (LED_1 OFF) ------------ */
			FR_2.MSG_ID = 0x100;
			FR_2.RTR = 0;
			FR_2.DLC = 0x01;
			FR_2.BYTE_A = 0x000000AA;		/* LED_1 OFF */
			FR_2.BYTE_B = 0x00000000;
		/* ---------------------------------------------------------- */
		
		while(--i >= 1)
		{
			UART_TX_STRING("\r\nBEFORE TX (NODE-2) - 1");
			
			CAN_TX_FRAME(FR_1);
			
			UART_TX_STRING("\r\nAFTER TX (NODE-2) - 1\r\n");
		
			LCD_CMD(0xC2);
			
			LCD_PRINT_CHAR(0x7F);
				
			#if RELEASE
				delay_ms(400);
			#endif
			
			UART_TX_STRING("\r\nBEFORE TX (NODE-2) - 2");
			
			CAN_TX_FRAME(FR_2);
			
			UART_TX_STRING("\r\nAFTER TX (NODE-2) - 2\r\n");
			
			LCD_CMD(0xC2);
			
			LCD_PRINT_CHAR(' ');
			
			#if RELEASE
				delay_ms(400);
			#endif
		}
	}
/* ------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------- */
	void NODE_3_TX(void)
	{
		__uint8_t i = 11;
		
		CAN_STD_FRAME FR_3, FR_4;
		
		/* ------------ CAN FRAME for NODE-3 (LED_2 ON) ------------ */		
			FR_3.MSG_ID = 0x101;
			FR_3.RTR = 0;
			FR_3.DLC = 0x01;
			FR_3.BYTE_A = 0x000000BB;		/* LED_2 ON */
			FR_3.BYTE_B = 0x00000000;
		/* --------------------------------------------------------- */
			
		/* ------------ CAN FRAME for NODE-3 (LED_2 OFF) ------------ */
			FR_4.MSG_ID = 0x101;
			FR_4.RTR = 0;
			FR_4.DLC = 0x01;
			FR_4.BYTE_A = 0x000000AA;		/* LED_2 OFF */
			FR_4.BYTE_B = 0x00000000;
		/* ---------------------------------------------------------- */
		
		while(--i >= 1)
		{
			UART_TX_STRING("\r\nBEFORE TX (NODE-2) - 1");
			
			CAN_TX_FRAME(FR_3);
			
			UART_TX_STRING("\r\nAFTER TX (NODE-2) - 1\r\n");
		
			LCD_CMD(0xCD);
			
			LCD_PRINT_CHAR(0x7E);
				
			#if RELEASE
				delay_ms(400);
			#endif
			
			UART_TX_STRING("\r\nBEFORE TX (NODE-2) - 2");
			
			CAN_TX_FRAME(FR_4);
			
			UART_TX_STRING("\r\nAFTER TX (NODE-2) - 2\r\n");
			
			LCD_CMD(0xCD);
			
			LCD_PRINT_CHAR(' ');
			
			#if RELEASE
				delay_ms(400);
			#endif
		}
	}
/* ------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------- */
	void NODE_4_TX(__uint8_t STAT)
	{		
		CAN_STD_FRAME FR_5, FR_6, FR_7;
		
		/* ------------- CAN FRAME for NODE-4 (MOTOR CLOCKWISE) ------------- */		
			FR_5.MSG_ID = 0x102;
			FR_5.RTR = 0;
			FR_5.DLC = 0x01;
			FR_5.BYTE_A = 0x000000CC;		/* ROTATE MOTOR CLOCKWISE */
			FR_5.BYTE_B = 0x00000000;
		/* ------------------------------------------------------------------ */
			
		/* ------------ CAN FRAME for NODE-4 (MOTOR C.CLOCKWISE) ------------ */
			FR_6.MSG_ID = 0x102;
			FR_6.RTR = 0;
			FR_6.DLC = 0x01;
			FR_6.BYTE_A = 0x000000BB;		/* ROTATE MOTOR COUNTER_CLOCKWISE */
			FR_6.BYTE_B = 0x00000000;
		/* ------------------------------------------------------------------ */
		
		/* ---------------- CAN FRAME for NODE-4 (MOTOR OFF) ---------------- */
			FR_7.MSG_ID = 0x102;
			FR_7.RTR = 0;
			FR_7.DLC = 0x01;
			FR_7.BYTE_A = 0x000000AA;		/* MOTOR OFF */
			FR_7.BYTE_B = 0x00000000;
		/* ------------------------------------------------------------------ */
		
		if(STAT == 1)
		{			
			UART_TX_STRING("\r\nBEFORE TX (NODE-4) - 1");
			
			CAN_TX_FRAME(FR_5);
			
			UART_TX_STRING("\r\nAFTER TX (NODE-4) - 1\r\n");
		}
		else if(STAT == 2)
		{			
			UART_TX_STRING("\r\nBEFORE TX (NODE-4) - 2");
			
			CAN_TX_FRAME(FR_6);
			
			UART_TX_STRING("\r\nAFTER TX (NODE-4) - 2\r\n");
		}
		
		#if RELEASE
			delay_ms(3000);
		#endif
		
		UART_TX_STRING("\r\nBEFORE TX (NODE-4) - 3");
			
			CAN_TX_FRAME(FR_7);
			
		UART_TX_STRING("\r\nAFTER TX (NODE-4) - 3\r\n");
	}
/* ------------------------------------------------------------------------------------- */
