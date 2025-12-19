/*
 * uartFunctions.c
 *
 *  Created on: Jan 29, 2021
 *      Author: 123
 */
#include "uartFunctions.h"


extern UART_HandleTypeDef huart1;

//*************************************************************************

void sendOK( void )
{
	clear_uart_buff();
	HAL_UART_Transmit( &huart1, (uint8_t*)"OK", 3, 50);
	//clear_uart_buff();
}
//-------------------------------------------------------------------------

void uartWritePixel( void )
{
	int addr = 0;
	rgb color;
	HAL_UART_Transmit(&MYUART, (uint8_t*)"ADRS", 4, 100);
	addr = takeAddr();
	while(uart_available()) uart_read();
	HAL_UART_Transmit(&MYUART, (uint8_t*)"COLR", 4, 100);
	color = takeColor();
	sendOK();
	while(uart_available()) uart_read();
	ledLine[addr] = color;
}
//------------------------------------------------------------------------
bool uartWriteLine(void)
{
	//while(uart_available()) uart_read();
	//HAL_UART_Transmit( &huart1, (uint8_t*)"OK", 2, 10 );
	sendOK();
	__HAL_UART_DISABLE_IT(&MYUART, UART_IT_RXNE); // выкл прерывания по уарту

	//HAL_StatusTypeDef st = HAL_UART_Receive_DMA(&MYUART, (uint8_t*) ledLine, LED_COUNT * 3);
	HAL_StatusTypeDef st = HAL_UART_Receive(&MYUART, (uint8_t*) ledLine, LED_COUNT * 3, 1000);
	__HAL_UART_ENABLE_IT(&MYUART, UART_IT_RXNE);
	if (st ==  HAL_OK) return true;
	else return false;
}
//**************************************************************************

//--------------------------------------------------------------------------
int takeAddr( void )
{
	uint8_t buff[10];
	for(int i = 0; i < 10; i++) buff[i] = 0;
	while ( uart_available() < 10 );
	for ( int i = 0; i < 10; i++ )
	{
		buff[i] = uart_read();
	}
	buff[10] = 0;
	int addr = atoi((char*) buff);
	return addr;

}
//--------------------------------------------------------------------------
rgb takeColor(void)
{
	rgb color;
	color.r = 0; color.g = 0; color.b = 0;
	while(uart_available() < 3);
	color.r = uart_read();
	color.g = uart_read();
	color.b = uart_read();
	return color;
}
//--------------------------------------------------------------------------
