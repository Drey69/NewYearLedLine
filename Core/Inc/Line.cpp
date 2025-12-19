/*
 * Line.cpp
 *
 *  Created on: 23 нояб. 2021 г.
 *      Author: AnderyP
 */


#include <Line.hpp>

Line::Line(int len)  : lenght(len) {
	rgbLeds = nullptr;
	hsvLeds = nullptr;
	LastLed = len-1;
}
Line::~Line() {}
//-------------------------------проверка на пустоту указателя--------------------------
bool Line::rgbCheckprt() {
	if ( rgbLeds == nullptr ) return false;
	return true;
}
//--------------------------------------------------------------------------------------
bool Line::hsvCheckptr() {
	if ( hsvLeds == nullptr ) return false;
	return true;
}
//-------------------------------проверка правильности координат------------------------
bool Line::checkCoord(int x)
{
	return (x > FirstLed && x < LastLed);
}
//-------------------------------в право от конца в сторону начала----------------------
void Line::scrollRight(bool roll)
{
	hsv8 tempHsv = hsvLeds[FirstLed];
	rgb tempRgb = rgbLeds[FirstLed];

	for ( int i = 0; i < lenght; i-- )
	{
		if (active == HSV_type) hsvLeds[i] = hsvLeds[i+1];
		else rgbLeds[i] = rgbLeds[i+1];
	}
	if (roll)
	{
		if (active == HSV_type) hsvLeds[LastLed] = tempHsv;
		else rgbLeds[LastLed] = tempRgb;
	}
	else
	{
		if (active == HSV_type) hsvLeds[LastLed] = HsvBlack;
		else rgbLeds[LastLed] = RgbBlack;
	}
}
// в лево это от начала ленты к концу
void Line::scrollLeft(bool roll)// если roll = true то крутим по кргугу иначе просто сдвиг с гашением
{

	hsv8 tempHsv = hsvLeds[LastLed];
	rgb tempRgb = rgbLeds[LastLed];

	for ( int i = LastLed; i > 0; i-- )
	{
		if (active == HSV_type) hsvLeds[i] = hsvLeds[i-1];
		else rgbLeds[i] = rgbLeds[i-1];
	}
	if (roll)
	{
		if (active == HSV_type) hsvLeds[0] = tempHsv;
		else rgbLeds[0] = tempRgb;
	}
	else
	{
		if (active == HSV_type) hsvLeds[0] = HsvBlack;
		else rgbLeds[0] = RgbBlack;
	}

}
//-------------------------------закрасить пиксель со всеми проверками------------------
void Line::setHsvPixel(int addr, hsv8 color)
{
	if (!hsvCheckptr()) return;						//наверно можно удалить если будет медлить
	if (checkCoord(addr)) hsvLeds[addr] = color;
}
//-------------------------------залить одним цветом линию------------------------------
void Line::fillLine(hsv8 color, int x1, int x2)
{
	if (!hsvCheckptr()) return;					//усли указатель пустой
	int tempMin = (x1 < x2) ? x1 : x2;
	int tempMax = (x1 > x2) ? x1 : x2;
	for (int i = tempMin; i <= tempMax; i++)
	{
		//hsvLeds[i] = color; 	//без проверки правильности координат, работает быстрее
		setHsvPixel(i, color);	// с проверкой
	}
}
//-------------------------------очистить всю ленту-------------------------------------
void Line::hsvClearLine()
{
	for ( int i = 0; i < lenght; i++ )
	{
		hsvLeds[i]  = HsvBlack;
	}
}
//--------------------------------------------------------------------------------------
void Line::rgbClearLine()
{
	for ( int i = 0; i < lenght; i++ )
	{
		rgbLeds[i]  = RgbBlack;
	}
}
//------------------------------установить активным тип цвета ргб или хсв---------------
void Line::setActive(ColoreType ColoreMode) { active = ColoreMode; }
//------------------------------вся лента меняет цвет-----------------------------------
void Line::hsvRainbowColorChange(int x1, int x2)
{
	int tempMin = (x1 < x2) ? x1 : x2;
	int tempMax = (x1 > x2) ? x1 : x2;
	for (int i = tempMin; i <= tempMax; i++)
	{
		if ( checkCoord(i)) hsvLeds[i].hue++;
	}
}
//------------------------------увеличить яркость пикселя-------------------------------
void Line::increaseBrightPixel(int addr, int step)
{
	if ( !checkCoord(addr) ) return;
	if ( hsvLeds[addr].hue + step > 255 )
	{
		hsvLeds[addr].hue = 255;
		return;
	}
	hsvLeds[addr].hue += step;
}
//------------------------------уменьшить яркость пикселя-------------------------------
void Line::decreaseBrightPixel(int addr, int step)
{
	if ( !checkCoord(addr) ) return;
	if ( hsvLeds[addr].hue > step )
	{
		hsvLeds[addr].hue -= step;
		return;
	}
	hsvLeds[addr].hue = 0;
}
//------------------------------увеличить яркость линии---------------------------------
void Line::increaseBrightLine(int x1, int x2, int step)
{
	if (!hsvCheckptr()) return;					//усли указатель пустой
	int tempMin = (x1 < x2) ? x1 : x2;
	int tempMax = (x1 > x2) ? x1 : x2;
	for (int i = tempMin; i <= tempMax; i++)
		increaseBrightPixel(i, step);
}
//------------------------------уменьшить яркость пикселя-------------------------------
void Line::decreaseBrightLine(int x1, int x2, int step)
{
	if (!hsvCheckptr()) return;					//усли указатель пустой
	int tempMin = (x1 < x2) ? x1 : x2;
	int tempMax = (x1 > x2) ? x1 : x2;
	for (int i = tempMin; i <= tempMax; i++)
		decreaseBrightPixel(i, step);
}
//------------------------------радуга по длинне ленты----------------------------------
void Line::fillLineRainbow(uint8_t bright)
{
	hsv8 color = { 1, MaxSaturation, bright };
	for ( int i = FirstLed; i < lenght; i ++ )
	{
		setHsvPixel(i, color);
		color.hue++;
	}
}
//--------------------------------------------------------------------------------------
hsv8 Line::generateRandomColor(void)
{
		hsv8 rez;
		rez.h = rand() % (255);
		rez.s = 255;
		rez.v = rand() % (255);
		return rez;
}
//---------------------------------------эффеккты---------------------------------------
//--------------------------------------------------------------------------------------
bool Line::blow2d (BlowData * blow)
{
	bool rez = false;
	if (blow->step < blow->size)
	{
		blow->data[blow->step] = blow->color; //рисуем новую точку
		blow->step++;
	}
	for (int i = 0; i < blow->size; i++)// гасим не много ленту на один шаг гашения
	{
	//blow->data[i].v -= blow->stepDown; // гасим не много ленту на один шаг гашения
		if (blow->data[i].v)
			{
			if (blow->data[i].v - blow->stepDown > 0)
			{
				blow->data[i].v -= blow->stepDown; // гасим не много ленту на один шаг гашения
				rez = true; 	//если еще хоть один светися возвращаем тру
			}
			else
			{
				blow->data[i].v = 0;
			}
			}
	}
	for ( int i = 0; i <= blow->size; i++)	//переносим все на ленту в две стороны
	{
		//hsvSetPixel(blow->data[i], blow->pos + i);
		//hsvSetPixel(blow->data[i], blow->pos - i);
		setHsvPixel(blow->pos + i, blow->data[i]);
		setHsvPixel(blow->pos - i, blow->data[i]);
	}
	return rez; //вызываем пока не вернет false
}
//--------------------------------------------------------------------------------------
BlowData* Line::generateBlowData()
{
	hsv8 col = generateRandomColor();
	col.value = curentValue;
	int s = 5 + rand() % 10;     //размер от 10 до 30 в обе стороны
	int p = rand() % lenght;
	if ( p < s ) p = s;	// коректировка координат пожже попробывать отключить
	if (p + s >= lenght) p = lenght - s;	/// тоже
	return new BlowData(p, s, &col);
}
//--------------------------------------------------------------------------------------
void Line::resetBlowData( BlowData * d)
{
	hsv8 col = generateRandomColor();
	col.value = curentValue;
	int s = 5 + rand() % 10;     //размер от 10 до 30 в обе стороны
	int p = rand() % lenght;
	if ( p < s ) p = s;	// коректировка координат пожже попробывать отключить
	if (p + s >= lenght) p = lenght - s;	/// тоже
	d->color = col;
	d->pos = p;
	d->size = s;
	d->step = 0;
	d->stepDown = d->color.v / (d->size - 1); // шаг для понижения яркости
	for (int i = 0; i < d->size; i++)
		d->data[i] = {0,0,0};

}
//--------------------------------------------------------------------------------------
void Line::starsSetReset(int starsCoun)
{
	hsv8 white = {1,1,255};
	if (stars == nullptr) return;
	for ( int i = 0; i < starsCount; i++)
	{
		if (stars[i].state)
		{
			stars[i].state = 0;
			setHsvPixel(stars[i].pos, stars[i].prevColor);
			stars[i].pos = rand() % LED_COUNT;
		}
		else
		{
			stars[i].state = 1;
			stars[i].prevColor = hsvLeds[stars[i].pos];
			setHsvPixel(stars[i].pos, white);
		}
	}
}
//--------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------




