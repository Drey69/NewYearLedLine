/*
 * ws2812.h
 *
 *  Created on: Jan 23, 2021
 *      Author: 123
 */

#ifndef INC_WS2812_H_
#define INC_WS2812_H_
#ifdef __cplusplus
extern "C" {
#endif
//--------------------------------------------------

#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "extern.h"

#define DELAY_LEN 120
#define LED_COUNT 70
//#define LED_COUNT1 30
#define ARRAY_LEN DELAY_LEN + LED_COUNT*24
#define HIGH 80
#define LOW 40
#define BitIsSet(reg, bit) ((reg & (1<<bit)) != 0)


void hsvClear(void);
void hsvSinc(void);
void hsvShowSinc(void);
void hsvSetPixel(hsv8 color, int addr);
hsv8 hsvGetPixel(int addr);
bool hsvDecreaseBright(int addr, int step);
bool hsvIncreaseBright(int addr, int step);
bool hsvIncreaseLineBright(int step);
bool hsvDecreaseLineBright(int step);
bool hsvDecreaseCastomLineBright(int posl, int posh, int step);

void ws2812_init(void);
void ws2812_pixel_rgb_to_buf_dma(uint8_t Rpixel , uint8_t Gpixel, uint8_t Bpixel, uint16_t posX);
void setColorInBuffByBytes(uint8_t R, uint8_t G, uint8_t B, int16_t addr);
void clearLedLine(void);
void clearLedLineBuf(void);
void syncBuffers(void);
void ledShowSync(void);
rgb setHSV_fast(uint8_t h, uint8_t s, uint8_t v);
void HSVtoRGB_360(uint8_t *r, uint8_t *g, uint8_t *b, uint16_t h, uint16_t s, uint16_t v);
rgb setHSV(uint8_t h, uint8_t s, uint8_t v);

void setPixRgb(rgb* col, int pos);
void setPixHsv(hsv8* col, int pos);
void shiftleft();
void shiftRight();
uint8_t isPixelOn(int);
rgb getPixel(int pos);
//--------------------------------------------------
#ifdef __cplusplus
}
#endif
#endif /* INC_WS2812_H_ */
