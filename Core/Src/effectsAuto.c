/*
 * effectsAuto.c
 *
 *  Created on: 27 янв. 2021 г.
 *      Author: 123
 */
#include "effectsAuto.h"

#include "stdint.h"
#include "main.h"

#define MAX(a,b) ((a) > (b) ? (a) : (b))

extern rgb  ledLine[LED_COUNT];
extern uint8_t readyLineFlag;

//********************************************************


//--------------------------------------------------------

void eff_rainbow(void)
{
	const int del = 10;
	int i = 0;
	for ( i = 0; i < 256; i++)	// red up
		{
			writeLine(i, 0, 0);
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	for ( i = 0; i < 256; i++)	// red full and green up
		{
			writeLine(255, i, 0);
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	for ( i = 255; i > 0; i--)	// green full and red down
		{
			writeLine(i, 255, 0);
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	for ( i = 0; i < 256; i++)	// green full and blue up
		{
			writeLine(0, 255, i);
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	for ( i = 255; i > 0; i--)
		{
			writeLine(0, i, 255);	//blue full and green douw
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	for ( i = 0; i < 256; i++)	// blue full and red up
		{
			writeLine(i, 0, 255);
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	for ( i = 255; i > 0; i--)
		{
			writeLine(255, 0, i);	//red full and blue douw
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	for ( i = 255; i > 0; i--)	// just red down
		{
			writeLine(i, 0, 0);
			randomStar2();
			while(readyLineFlag);
			led_Show();
			HAL_Delay(del);
		}
	writeLine(0, 0, 0);
	while(readyLineFlag);
	led_Show();
	//HAL_Delay(del);
}
//--------------------------------------------------------

void writeLine(uint8_t R, uint8_t G, uint8_t B)
{
	for(uint16_t led = 0; led < LED_COUNT; led++)
	{
		setColorInBuffByBytes(R, G, B, led);
	}
}
//--------------------------------------------------------

void writeHalfLine(int half, rgb color)
{

	if ( half ) writeCastomLine(CENTER_POS, LED_COUNT, color);
	else writeCastomLine(FIRST_POS, CENTER_POS, color);

}

void writeCastomLine( int posStart, int posStop, rgb color)
{
	for ( int i = posStart; i <= posStop; i++ )
	{
		setColorInBuffByBytes(color.r, color.g, color.b, i);
	}
}


void eff_Turn1(int side, int britns)
{
	/*
	 * первый диод на 30 % яркости
	 * потом 20% от количества ледов
	 * потом хвост убавляется яркость на каждом диоде на яркость / количество диодов
	 */
	static int BufIsReadi = 0;
	static rgb ledBuff[LED_COUNT1];
	int fullBrightCount = LED_COUNT1 / 5;
	int coeffDouwn = britns / (LED_COUNT1-fullBrightCount-1);
	hsv8 hsv;
	hsv.h = 10;
	hsv.s = 255;
	hsv.v = (uint8_t)britns;
	if ( BufIsReadi == 0)
	{
		for (int i = 0; i < LED_COUNT1; i++)
		{
			if ( i == 0 ) ledBuff[i] = setHSV_fast(hsv.h, hsv.s, hsv.v / 3);
			if ( i > 0 && i <= fullBrightCount ) ledBuff[i] = setHSV_fast(hsv.h, hsv.s, hsv.v);
			if ( i > fullBrightCount )
			{
				hsv.v -= coeffDouwn;
				ledBuff[i] = setHSV_fast(hsv.h, hsv.s, hsv.v);
			}
		}
		BufIsReadi = 0xFF;
	}
	static uint16_t pos = 0;
	int16_t ledPos;
	if (side == TURN_LEFT) ledPos = 0+pos;
	else ledPos = LED_COUNT-pos-1;

	for (int i = 0; i < LED_COUNT1; i++)
	{
		setColorInBuffByBytes(ledBuff[i].r, ledBuff[i].g, ledBuff[i].b, ledPos - i * side);
		if ( ledPos < 0 - LED_COUNT1 ) break;
		if ( ledPos > LED_COUNT1 + LED_COUNT) break;
	}
	if (++pos >= (LED_COUNT1 + LED_COUNT)) pos = 0;



}
//--------------------------------------------------------
