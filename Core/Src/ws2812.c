/*
 * ws2812.c
 *
 *  Created on: Jan 23, 2021
 *      Author: 123
 */

#include "ws2812.h"


//----------------------------------------------------------------------------
extern uint8_t readyLineFlag;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
uint16_t BUF_DMA[ARRAY_LEN] = {0};

volatile rgb ledLine[LED_COUNT];
volatile hsv8 hsvLine[LED_COUNT];
//************************************first HSV*******************************
void hsvClear(void)
{
	for(int i = 0; i < LED_COUNT; i++)
	{
		hsvLine[i] =  (hsv8){{0},{0},{0}};
	}
}
 void hsvSinc(void)
{
	rgb pixel;
	for ( int i = 0; i < LED_COUNT; i++ )
	{
		pixel = setHSV(hsvLine[i].h, hsvLine[i].s, hsvLine[i].v);
		ws2812_pixel_rgb_to_buf_dma(pixel.r, pixel.g, pixel.b,i);
	}
}
//----------------------------------------------------------------------------
void hsvShowSinc(void)
{
	hsvSinc();
	readyLineFlag = 1;
	HAL_TIM_PWM_Start_DMA(&htim3,TIM_CHANNEL_1, (uint32_t*)BUF_DMA, ARRAY_LEN);
}
//----------------------------------------------------------------------------
void hsvSetPixel(hsv8 color, int addr)
{
	hsvLine[addr] = color;
}
//----------------------------------------------------------------------------
hsv8 hsvGetPixel(int addr){	return hsvLine[addr]; }
//----------------------------------------------------------------------------
bool hsvDecreaseBright(int addr, int step)
{
	if ( hsvLine[addr].v > step)  hsvLine[addr].v -= step;
	else { hsvLine[addr].v = 0; return false;}
	return true;
}
//----------------------------------------------------------------------------
bool hsvIncreaseBright(int addr, int step)
{
	if ( (hsvLine[addr].v + step) >= 255 )
	{
		hsvLine[addr].v = 255;
		return false;			//false если уже не прибавляется
	}
	else
	{
		hsvLine[addr].v += step;
		return true;
	}
}
//----------------------------------------------------------------------------
bool hsvIncreaseLineBright(int step)
{
	bool rez = false;
	for (int i = 0; i < LED_COUNT; i++)
	{
		if (hsvIncreaseBright(i, step)) rez = true;
	}
	return rez;   // true если еще хоть один пиксель светится не на полную
}
//----------------------------------------------------------------------------
bool hsvDecreaseLineBright(int step)
{
	bool rez = false;
	for (int i = 0; i < LED_COUNT; i++)
	{
		if (hsvDecreaseBright(i, step)) rez = true;
	}
	return rez;   // true если еще хоть один пиксель светится
}
//----------------------------------------------------------------------------
bool hsvDecreaseCastomLineBright(int posl, int posh, int step)
{
	if (posl < 0 || posh >= LED_COUNT) return false;
	bool rez = false;
	for (int i = posl; i <= posh; i++)
	{
		if (hsvDecreaseBright(i, step)) rez = true;
	}
	return rez;   // true если еще хоть один пиксель светится
}

//******************************now RGB foo***********************************
void setColorInBuffByBytes(uint8_t R, uint8_t G, uint8_t B, int16_t numLed)
{
	if (numLed < 0 || numLed >= LED_COUNT) return;
	ledLine[numLed].r = R;
	ledLine[numLed].g = G;
	ledLine[numLed].b = B;
	ws2812_pixel_rgb_to_buf_dma(R, G, B, numLed);
}
//----------------------------------------------------------------------------

void setColorInBuffByInt(uint32_t rgb, uint16_t numLed)
{
	ledLine[numLed].r = (uint8_t)((rgb >> 16) & 0xFF);
	ledLine[numLed].g = (uint8_t)((rgb >> 8) & 0xFF);
	ledLine[numLed].b = (uint8_t)(rgb & 0xFF);
	ws2812_pixel_rgb_to_buf_dma(ledLine[numLed].r , ledLine[numLed].g, ledLine[numLed].b, numLed);
}
//----------------------------------------------------------------------------
rgb setHSV_fast(uint8_t hue, uint8_t sat, uint8_t val)
{
	rgb led;
	uint8_t h = ((24 * hue / 17) / 60) % 6;
	uint8_t vmin = (long)val - val * sat / 255;
	uint8_t a = (long)val * sat / 255 * (hue * 24 / 17 % 60) / 60;
	uint8_t vinc = vmin + a;
	uint8_t vdec = val - a;
	switch (h)
	{
	case 0: led.r = val; led.g = vinc; led.b = vmin; break;
	case 1: led.r = vdec; led.g = val; led.b = vmin; break;
	case 2: led.r = vmin; led.g = val; led.b = vinc; break;
	case 3: led.r = vmin; led.g = vdec; led.b = val; break;
	case 4: led.r = vinc; led.g = vmin; led.b = val; break;
	case 5: led.r = val; led.g = vmin; led.b = vdec; break;
	}
	return led;
}
//-----------------------------------------------------------------------------
void HSVtoRGB_360(uint8_t *r, uint8_t *g, uint8_t *b, uint16_t h, uint16_t s, uint16_t v)
{
	// R,G,B from 0-255, H from 0-360, S,V from 0-100
	int i;
	float RGB_min, RGB_max;
	RGB_max = v*2.55f;
	RGB_min = RGB_max*(100 - s) / 100.0f;

	i = h / 60;
	int difs = h % 60; // factorial part of h

					   // RGB adjustment amount by hue
	float RGB_Adj = (RGB_max - RGB_min)*difs / 60.0f;

	switch (i) {
	case 0:
		*r = RGB_max;
		*g = RGB_min + RGB_Adj;
		*b = RGB_min;
		break;
	case 1:
		*r = RGB_max - RGB_Adj;
		*g = RGB_max;
		*b = RGB_min;
		break;
	case 2:
		*r = RGB_min;
		*g = RGB_max;
		*b = RGB_min + RGB_Adj;
		break;
	case 3:
		*r = RGB_min;
		*g = RGB_max - RGB_Adj;
		*b = RGB_max;
		break;
	case 4:
		*r = RGB_min + RGB_Adj;
		*g = RGB_min;
		*b = RGB_max;
		break;
	default:		// case 5:
		*r = RGB_max;
		*g = RGB_min;
		*b = RGB_max - RGB_Adj;
		break;
	}
}
//---------------------------------------------------------------------------

rgb setHSV(uint8_t h, uint8_t s, uint8_t v) {
	float r, g, b;
	rgb led;
	float H = (float)h / 255;
	float S = (float)s / 255;
	float V = (float)v / 255;

	int i = (int)(H * 6);
	float f = H * 6 - i;
	float p = V * (1 - S);
	float q = V * (1 - f * S);
	float t = V * (1 - (1 - f) * S);

	switch(i % 6){
	case 0: r = V, g = t, b = p; break;
	case 1: r = q, g = V, b = p; break;
	case 2: r = p, g = V, b = t; break;
	case 3: r = p, g = q, b = V; break;
	case 4: r = t, g = p, b = V; break;
	case 5: r = V, g = p, b = q; break;
	}
	led.r = r * 255;
	led.g = g * 255;
	led.b = b * 255;
	return led;
}
//------------------------------------------------------------------------

void ws2812_init(void)
{
  volatile uint16_t i;
  for ( i = 0; i < DELAY_LEN; i++ )BUF_DMA[i] = 0;
  for ( i = DELAY_LEN; i < ARRAY_LEN; i++ ) BUF_DMA[i] = LOW;
}
//----------------------------------------------------------------------------

void syncBuffers(void)
{
	volatile uint16_t i;
	for ( i = 0; i < LED_COUNT; i++ )
		ws2812_pixel_rgb_to_buf_dma(ledLine[i].r , ledLine[i].g, ledLine[i].b, i);
}
//----------------------------------------------------------------------------

void clearLedLineBuf(void)
{
	volatile uint16_t i = 0;
	//for ( i = DELAY_LEN; i < ARRAY_LEN; i++ ) BUF_DMA[i] = LOW;
	for ( i = 0; i < LED_COUNT; i++ )
	{
		ledLine[i].r = 0;
		ledLine[i].g = 0;
		ledLine[i].b = 0;
	}
}
void clearLedLine(void)
{
	volatile uint16_t i = 0;
	//for ( i = DELAY_LEN; i < ARRAY_LEN; i++ ) BUF_DMA[i] = LOW;
	for ( i = 0; i < LED_COUNT; i++ )
		{
		ledLine[i].r = 0;
		ledLine[i].g = 0;
		ledLine[i].b = 0;
		ws2812_pixel_rgb_to_buf_dma(0 , 0, 0, i);
		}
}
//----------------------------------------------------------------------------

void ledShowSync(void)
{
	syncBuffers();
	readyLineFlag = 1;
	HAL_TIM_PWM_Start_DMA(&htim3,TIM_CHANNEL_1, (uint32_t*)BUF_DMA, ARRAY_LEN);
}
//----------------------------------------------------------------------------

void ws2812_pixel_rgb_to_buf_dma(uint8_t Rpixel , uint8_t Gpixel, uint8_t Bpixel, uint16_t posX)

{
  register uint16_t i;
  for(i=0;i<8;i++)
  {
    if (BitIsSet(Rpixel,(7-i)) == 1)
    {
      BUF_DMA[DELAY_LEN+posX*24+i+8] = HIGH;
    }else
    {
      BUF_DMA[DELAY_LEN+posX*24+i+8] = LOW;
    }
    if (BitIsSet(Gpixel,(7-i)) == 1)
    {
      BUF_DMA[DELAY_LEN+posX*24+i+0] = HIGH;
    }else
    {

    	BUF_DMA[DELAY_LEN+posX*24+i+0] = LOW;
    }
    if (BitIsSet(Bpixel,(7-i)) == 1)
    {
      BUF_DMA[DELAY_LEN+posX*24+i+16] = HIGH;
    }else
    {
      BUF_DMA[DELAY_LEN+posX*24+i+16] = LOW;
    }
  }
}
///---------------------------------------------------------------------------

void setPixRgb(rgb* col, int pos)
{
	ledLine[pos] = *col;
}
//----------------------------------------------------------------------------

void setPixHsv(hsv8* col, int pos)
{
	ledLine[pos] = setHSV_fast(col->h, col->s , col->v);
}
//-----------------------------------------------------------------------------

void shiftleft()
{
	rgb pixL = ledLine[LED_COUNT-1];
	for (int i = LED_COUNT-1; i > 0; i-- )
	{
		ledLine[i] = ledLine[i-1];
	}
	ledLine[0] = pixL;
}
//------------------------------------------------------------------------------

void shiftRight()
{
	rgb pixR = ledLine[0];
	for (int i = 0; i < LED_COUNT-1; i++ )
	{
		ledLine[i] = ledLine[i+1];
	}
	ledLine[LED_COUNT-1] = pixR;
}
//------------------------------------------------------------------------------
uint8_t isPixelOn(int pos)
{
	uint8_t rez = ledLine[pos].r | ledLine[pos].g | ledLine[pos].b;
	return rez;
}
//--------------------------------------------------------------------------------
rgb getPixel(int pos)
{
	return ledLine[pos];
}
//----------------------------------------------------------------------------------
bool decreaseLedBright(int step, int addr)
{
	float b = ((float)(255 - step) / 255);
	rgb led = getPixel(addr);
	led.r = (byte)(led.r * b);
	led.g = (byte)(led.g * b);
	led.b = (byte)(led.b * b);
	setPixRgb(&led, addr);
	return isPixelOn(addr);
} // true если диод еще не погас светится еще чхоть уток
//----------------------------------------------------------------------------------
bool decreaseLineBright(int step)
{
	bool rez = false;
	for (int i = 0; i < LED_COUNT; i++)
	if (decreaseLedBright(step, i)) rez = true;
	return rez;
}	//	true усли хоть один диод светится хоть чуток
//-----------------------------------------------------------------------------------
