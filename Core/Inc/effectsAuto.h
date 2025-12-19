/*
 * effectsAuto.h
 *
 *  Created on: 27 янв. 2021 г.
 *      Author: 123
 */

#ifndef INC_EFFECTSAUTO_H_
#define INC_EFFECTSAUTO_H_
#include "ws2812.h"
#include "main.h"
#include "extern.h"
#define BRIRGHT_TURN_SIGNAL 180
#define TEST_BRIGHT		50
#define BRIRGHTNES_DOWN_STEP	2
#define FIRST_POS 0
#define CENTER_POS LED_COUNT / 2
#define setPixel setColorInBuffByBytes

#define DELAY_LED_MOVE 5
#define DELAY_BRIRGHTNES_DOWN 15
#define TURN_LEFT 1
#define TURN_RIGHT -1
//-----------------------------void eff_Turn1
#define LED_COUNT1 20

//************COLORS**************************************
#define POVOROT_R 204
#define POVOROT_G 20
#define POVOROT_B 0

//********************************************************
void eff_Turn_Blocking(int);
void eff_rainbow(void);
void writeLine(uint8_t R, uint8_t G, uint8_t B);
void eff_Turn1(int side, int britns);
void writeHalfLine(int hafl, rgb color);
void writeCastomLine ( int posStart, int posStop, rgb color);


#endif /* INC_EFFECTSAUTO_H_ */
