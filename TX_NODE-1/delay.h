
/* Sample Header File which includes all the required delay functions */

#define P_CLK 60000000

void delay_s(unsigned short int SECONDS)
{
	T0PR = (P_CLK - 1);
	T0TCR = 0x00000001;
	while(T0TC < SECONDS);
	T0TCR = 0x00000003;
	T0TCR = 0x00000000;
}

void delay_ms(unsigned short int MILLI_SECONDS)
{
	T0PR = ((P_CLK / 1000) - 1);
	T0TCR = 0x00000001;
	while(T0TC < MILLI_SECONDS);
	T0TCR = 0x00000003;
	T0TCR = 0x00000000;
}

void delay_us(unsigned short int MICRO_SECONDS)
{
	T0PR = ((P_CLK / 1000000) - 1);
	T0TCR = 0x00000001;
	while(T0TC < MICRO_SECONDS);
	T0TCR = 0x00000003;
	T0TCR = 0x00000000;
}
