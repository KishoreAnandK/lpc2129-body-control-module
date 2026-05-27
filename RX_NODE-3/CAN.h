		/* ---------------- Header file for basic CAN support in LPC2129 ------------------ */

	#ifndef __PERIPHERALS_H__

		#define P_CLK_CAN 60000000
		
		typedef volatile unsigned char __uint8_t;
		typedef volatile unsigned short int __uint16_t;
		typedef volatile unsigned int __uint32_t;
		
		typedef volatile signed char __int8_t;
		typedef volatile signed short int __int16_t;
		typedef volatile signed int __int32_t;
		
		typedef volatile float __double32_t;
		typedef volatile double __double64_t;
		
	#endif

/* ------------------------------------------------------------------------------------------------- */
	typedef struct
	{
		__uint16_t MSG_ID;		/* Contains the 11-bit (STANDARD) Message ID */

		__uint8_t RTR;				/* 'Remote Transmission Request' bit */

		__uint8_t DLC;				/* 'Data Length Code' field (4-bits) */

		__uint32_t BYTE_A;		/* 'Data Bytes A' (BYTE 1 to BYTE 4) */

		__uint32_t BYTE_B;		/* 'Data Bytes B' (BYTE 5 to BYTE 8) */
	
	} CAN_STD_FRAME;
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	#define CAN2_RD2_PIN	(1 << 14)	/* CAN2 RD2 Functionality is available on P0.23 [01] */
	#define CAN2_TD2_PIN	(1 << 16)	/* CAN2 TD2 Functionality is available on P0.24 [01] */	
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	#define RESET_MODE				(0x01)	/* SET the CAN Bus to 'Reset Mode' (in C2MOD) */
	#define LISTEN_ONLY_MODE		(0x02)	/* SET the CAN Bus to 'Listen Only Mode' (in C2MOD) */
	#define SELF_TEST_MODE			(0x04)	/* SET the CAN Bus to 'Self Test Mode' (in C2MOD) */
	#define TX_PRIORITY_MODE		(0x08)	/* SET the CAN Bus to 'TX Priority Mode' (in C2MOD) */
	#define SLEEP_MODE				(0x10)	/* SET the CAN Bus to 'Sleep Mode' (in C2MOD) */
	#define REVERSE_POLARITY_MODE	(0x20)	/* SET the CAN Bus to 'Reverse Polarity Mode' (in C2MOD) */
	#define TEST_MODE				(0x80)	/* SET the CAN Bus to 'Test Mode' (in C2MOD) */

	#define NORMAL_MODE				(0x00)	/* SET the CAN Bus to 'Normal Mode' (in C2MOD) */
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	#define AccOff_ENABLE		(0x01)		/* ENABLE the CAN 'Access Filtering' (in AFMR) */
	#define AccBP_ENABLE		(0x02)		/* ACCEPT all the RX MESSAGES without AF (in AFMR) */
	
	#define eFCAN_ENABLE		(0x04)		/* ENABLE 'Full CAN' (with Access Filtering) */

	#define AF_DISABLE			(0x00)		/* DISABLE all the CAN 'Access Filtering' (in AFMR) */

	#define AF_CAN2_NUMBER				((1 << 29) | (1 << 13))		/* SELECT the CAN Controller 2 */
																	/* (001) at bit positions */
																	/* [31:29] and [15:13] */

	#define AF_IDENTIFIER(ID2, ID1)		((ID2 << 16) | (ID1 << 0))	/* SET the MESSAGE IDs to be */
																	/* ALLOWED, at bit positions */
																	/* [26:16] and [10:0] */

	#define AF_RAM_ADDR			((unsigned long *)0xE0038000)
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	#define CAN_SPEED	125000			/* The chosen CAN Controller Clock Speed is '125 KHz' */

	/* The VPB Clock is divided by this Baud Rate Prescaler (BRP) PLUS ONE to produce the CAN Clock */ 
	#define BRP_VAL		((P_CLK_CAN / (CAN_SPEED * 16)) - 1) 
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	#define TR_BIT		(0x01)		/* 'Transmission Request' bit (in C2CMR) */
	#define AT_BIT		(0x02)		/* 'Abort Transmission' bit (in C2CMR) */
	#define RRB_BIT		(0x04)		/* 'Release Receive Buffer' bit (in C2CMR) */
	#define CDO_BIT		(0x08)		/* 'Clear Data Overrun' bit (in C2CMR) */
	#define SRR_BIT		(0x10)		/* 'Self Reception Request' bit (in C2CMR) */
	#define STB1_BIT	(0x20)		/* 'SELECT Tx Buffer 1 for Transmission' bit (in C2CMR) */
	#define STB2_BIT	(0x40)		/* 'SELECT Tx Buffer 2 for Transmission' bit (in C2CMR) */
	#define STB3_BIT	(0x80)		/* 'SELECT Tx Buffer 3 for Transmission' bit (in C2CMR) */
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	#define RBS_FLAG	(C2GSR >> 0)		/* 'Receive Buffer Status' flag (in C2GSR) */
	#define DOS_FLAG	(C2GSR >> 1)		/* 'Data Overrun Status' flag (in C2GSR) */
	#define TBS_FLAG	(C2GSR >> 2)		/* 'Transmit Buffer Status' flag (in C2GSR) */
	#define TCS_FLAG	(C2GSR >> 3)		/* 'Transmit Complete Status' flag (in C2GSR) */
	#define RS_FLAG		(C2GSR >> 4)		/* 'Receive Status' flag (in C2GSR) */
	#define TS_FLAG		(C2GSR >> 5)		/* 'Transmit Status' flag (in C2GSR) */
	#define ES_FLAG		(C2GSR >> 6)		/* 'Error Status' flag (in C2GSR) */
	#define BS_FLAG		(C2GSR >> 7)		/* 'Bus Status' flag (in C2GSR) */
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	void CAN_Init_AF_OFF(void)
	{
		PINSEL1 |= CAN2_RD2_PIN | CAN2_TD2_PIN;		/* Select the CAN functionality */

		VPBDIV = 1;									/* Set the P_CLK frequency as 60 MHz */

		C2MOD = RESET_MODE;					/* DISABLE the CAN bus to configure the CAN settings */

		AFMR = AccBP_ENABLE;				/* Accept ALL the RX Messages without AF */

		C2BTR |= BRP_VAL;						/* Assign the calculated BRP value to this register */

		C2MOD = NORMAL_MODE;				/* Set the CAN bus to NORMAL (functional) mode (ENABLE the CAN bus) */
	}
/* ------------------------------------------------------------------------------------------------- */
	
/* ------------------------------------------------------------------------------------------------- */
	void CAN_Init_FULL_CAN(void)
	{
		PINSEL1 |= CAN2_RD2_PIN | CAN2_TD2_PIN;		/* Select the CAN functionality */

		VPBDIV = 1;									/* Set the P_CLK frequency as 60 MHz */

		C2MOD = RESET_MODE;		/* DISABLE the CAN bus to configure the CAN settings */

		AFMR = AccBP_ENABLE;	/* DISABLE the Acceptance Filtering */
		
		C2BTR |= BRP_VAL;		/* Assign the calculated BRP value to this register */

		/* Assign the CAN Controller Number along with the TWO MESSAGE IDs, occupying 4 bytes of space */
		
			*AF_RAM_ADDR = AF_CAN2_NUMBER | AF_IDENTIFIER(0x000, 0x101);	
		
			SFF_sa = (unsigned long)AF_RAM_ADDR;			/* Assign the starting address of */
																					/* 'Standard Frame Individual Address Table' */

		/* MAKE the remaining LUT POINTER REGISTERS to point at an unoccupied memory location */
			
			SFF_GRP_sa = ((unsigned long)AF_RAM_ADDR + 0x08);

			EFF_sa = ((unsigned long)AF_RAM_ADDR + 0x08);

			EFF_GRP_sa = ((unsigned long)AF_RAM_ADDR + 0x08);

			ENDofTable = ((unsigned long)AF_RAM_ADDR + 0x08);

		/* ---------------------------------------------------------------------------------- */
		
		AFMR = eFCAN_ENABLE;	/* ENABLE the 'Full CAN' mode (with Acceptance Filtering) */

		C2MOD = NORMAL_MODE;	/* Set the CAN bus to NORMAL (functional) mode (ENABLE the CAN bus) */
	}
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	void CAN_TX_FRAME(CAN_STD_FRAME MF1)
	{
		C2TID1 = MF1.MSG_ID;						/* Assign the MESSAGE ID to this TID register (Buffer 1) */

		C2TFI1 = (MF1.DLC << 16);			/* Assign the DLC to this TFI register [19:16] (Buffer 1) */

		if(MF1.RTR == 1)
			C2TFI1 |= (MF1.RTR << 30);	  /* If the FRAME to be transmitted is a 'REMOTE Frame', */
																		/* then SET the 30th bit of this TFI register (Buffer 1) */
		else
		{
			C2TFI1 &= ~(MF1.RTR << 30);	  /* If the FRAME to be transmitted is a 'DATA Frame', then */
																		/* CLEAR the 30th bit of this TFI register (Buffer 1) */
										  
			C2TDA1 = MF1.BYTE_A;					/* Assign the LOWER 4 bytes (from 1 to 4) to this TDA register */
			
			C2TDB1 = MF1.BYTE_B;					/* Assign the HIGHER 4 bytes (from 5 to 8) to this TDB register */
		}
		
		C2CMR = STB1_BIT | TR_BIT;			/* SELECT the 'Transmit Buffer 1' for transmission and */
																		/* START the frame transmission */
									
		while((TCS_FLAG & 1) == 0);			/* WAIT until the MESSAGE FRAME is 'Transmitted' Successfully */
	}	
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
	void CAN_RX_FRAME(CAN_STD_FRAME *MF1)
	{
		while((RBS_FLAG & 1) == 0);					/* WAIT until the MESSAGE FRAME is 'Received' Successfully */

		MF1->MSG_ID = C2RID;								/* COPY the MESSAGE ID from this RID register */

		MF1->DLC = ((C2RFS >> 16) & 0x0F);	/* COPY the DLC from this RFS register [19:16] */

		MF1->RTR = ((C2RFS >> 30) & 0x01);	/* COPY the RTR bit from this RFS register [30] */

		if(MF1->RTR == 0)
		{
			MF1->BYTE_A = C2RDA;					/* If the received frame is a DATA FRAME, then COPY the LOWER */
																		/* 4 bytes (from 1 to 4) from this RDA register */

			MF1->BYTE_B = C2RDB;					/* If the received frame is a DATA FRAME, then COPY the HIGHER */
																		/* 4 bytes (from 5 to 8) from this RDB register */
		}

		C2CMR = RRB_BIT;								/* SET this bit to RELEASE the MESSAGE so that it can be */
																		/* replaced by the next RECEIVED MESSAGE FRAME */
	}
/* ------------------------------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------------------------------- */
