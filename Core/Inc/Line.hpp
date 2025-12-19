/*
 * Line.h
 *
 *  Created on: 23 нояб. 2021 г.
 *      Author: AnderyP
 */

#ifndef SRC_LINE_H_
#define SRC_LINE_H_


#include "main.h"
#include "ws2812.h"
#include "effects.h"
#include "effectsAuto.h"
#include "extern.h"

struct BlowData
{
public:
	int pos;
	int size;	//размер половины взрыва от центра до края
	int step;
	hsv8 color;
	hsv8 * data;
	int stepDown;
	BlowData(){}
	BlowData(int p, int s, hsv8* col)
	{
		step = 0;
		pos = p;
		size = s;
		color = *col;
		data = new hsv8[size]; // буфер для формирования эффекта и работы с ним и переноса его на ленту
		stepDown = color.v / (size - 1); // шаг для понижения яркости
		for (int i = 0; i < size; i++)
			data[i] = {0,0,0};
	}
	~BlowData()
	{
		delete data;
	}
private:
};
struct Star
{
	int pos;
	uint8_t state;
	hsv8 prevColor;
};
enum ColoreType
{
	RGB_type,
	HSV_type
};
class Line {
public:
	Line(int len) ;
	virtual ~Line();

	ColoreType active = HSV_type; // default hsv, i like hsv )))
	rgb*	rgbLeds;
	hsv8*	hsvLeds;
	Star * stars;
	int starsCount;
	const hsv8 HsvBlack = {0,0,0};
	const rgb RgbBlack = {0,0,0};
	const uint8_t MaxValue = 255;
	const uint8_t MaxSaturation = 255;
	uint8_t curentValue = 200;


	void hsvClearLine(void);
	void rgbClearLine(void);
	void setActive(ColoreType);
	void scrollRight(bool roll = true);
	void scrollLeft(bool roll = true);	// if roll = false only shift, last led = black
	void setHsvPixel(int addr, hsv8 color);
	void fillLine(hsv8 color, int x1 = 0, int x2 = LED_COUNT - 1);
	void hsvRainbowColorChange(int x1 = 0, int x2 = LED_COUNT - 1);	//меняет hue у hsv на +1 всю линию
	void increaseBrightPixel(int addr, int step = 1);
	void decreaseBrightPixel(int addr, int step = 1);
	void increaseBrightLine(int x1, int x2, int step = 1);
	void decreaseBrightLine(int x1, int x2, int step = 1);
	void fillLineRainbow(uint8_t bright = 200);
	hsv8 generateRandomColor(void);
	void starsSetReset(int starsCount);

	//-----------------------------------------------------------------------------------------------------
	bool blow2d (BlowData * blow);
	BlowData*  generateBlowData();
	void resetBlowData( BlowData *);



	//-----------------------------------------------------------------------------------------------------
private:
	const uint16_t FirstLed = 0;
	uint16_t LastLed = 0;
	const int lenght;
	bool rgbCheckprt(void);
	bool hsvCheckptr(void);
	bool checkCoord(int x);
};



#endif /* SRC_LINE_H_ */
