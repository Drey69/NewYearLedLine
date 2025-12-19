/*
 * effects.h
 *
 *  Created on: Jan 29, 2021
 *      Author: 123
 */

#ifndef INC_EFFECTS_H_
#define INC_EFFECTS_H_


#ifdef __cplusplus
extern "C" {
#endif

#include "ws2812.h"
#include "main.h"

#include "stdint.h"
#include <stdbool.h>
#include "extern.h"

extern UART_HandleTypeDef huart1;
//***********************************************
typedef struct
{
	int pos;
	hsv8 color;
	int step;
	int size;
} boomData;
typedef struct
{
	int pos;
	hsv8 color;
	int ms;
	int lastTime;
}RuningPixel;
typedef struct
{
	int pos;
	hsv8 color;
	int ms;
	uint32_t lastTime;
	int8_t side;
}TravelerPixel;
//***********************************************

void led_Show(void);
void delay(uint32_t timeMs);
void fillRainbow(uint8_t val);
void setPixRgb(rgb* col, int pos);
hsv8 getRandomColorh();
rgb getRandomColor();
void pixelFill();
void randomize();
void boom (boomData* data );

void RuningLites(void);
void resetRuningLight(RuningPixel* pix);

void resetTravelerPixel(TravelerPixel* pix);
void TravelingPixels(void);

void mentovshina(void);
void starsFlash(int col);
void randomStar();
void randomStar2();



#ifdef __cplusplus
}
#endif
void showAll(void);
#endif /* INC_EFFECTS_H_ */
