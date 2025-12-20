/*
 * effects.c
 *
 *  Created on: Jan 29, 2021
 *      Author: 123
 */

#include "effects.h"
#include "new_effects.h"
#include "effectsAuto.h"

extern uint8_t readyLineFlag;
rgb black = {0,0,0};
hsv8 hsvBlack = {0,0,0};
boomData blow1 = {50,{10,255,180},0, 25};
boomData blow5 = {150,{50,255,180},0, 10};
boomData blow2 = {80,{90,255,180},0, 10};
boomData blow3 = {250,{150,255,180},0, 10};
boomData blow4 = {200,{200,255,180},0, 10};
rgb ledTest = {150,10,10};


void showAll(void)
{

	//while (9){ fillRainbow(200);}


	readyLineFlag = 0;
	while(1)
	{
	snow_effect(6000000);
	//starsFlash(1000);
	//mentovshina();
	//clearLedLine();
	//TravelingPixels();
	//RuningLites();
	//	eff_rainbow();
		//clearLedLine();
	/*	for (int j = 0; j < 50; j++)
		{

			for (int i = 0; i < 30; i++)
			{
				boom(&blow1);
				hsvShowSinc();
				delay(15);
			}

			blow1.color = getRandomColorh();
			blow1.color.v = 250;
			blow1.step = 0;
			blow1.pos = blow1.size / 2 + (rand() % (255 - blow1.size));

		}*/
	//	blowEffect(5, 100);
	//	randomize();
	//	pixelFill((rgb) {{10},{200},{10}});
		//fillRainbow(200);
//			for(int i = 0; i < 1000; i++)
//			{
//
//				shiftRight();
//				delay(5);
//
//				ledShowSync();
//				while(readyLineFlag);
//			}
//			int op = LED_COUNT + LED_COUNT1;
//			for(int pp = 0; pp < 10; pp++)
//			{
//				for ( int i = 0; i < op; i++ )
//				{
//					writeLine(0, 0, 0);
//					eff_Turn1(TURN_LEFT, 200);
//					led_Show();
//					while(readyLineFlag); // перед тем как менять чтото в памяти нужно даждатся отправки
//					delay(1);
//				}
//				for ( int i = 0; i < op; i++ )
//				{
//					writeLine(0, 0, 0);
//					eff_Turn1(TURN_RIGHT, 200);
//					led_Show();
//					while(readyLineFlag);
//					delay(1);
//				}
//			}
//			delay(20);
//			writeHalfLine(0, ledTest);
//			led_Show();
//			delay(300);
//			clearLedLine();
//			writeHalfLine(1, ledTest);
//			led_Show();
//			delay(300);
//			clearLedLine();
//			writeHalfLine(0, ledTest);
//			led_Show();
//			delay(300);
//			clearLedLine();
//			writeHalfLine(1, ledTest);
//			led_Show();
//			delay(300);
//			clearLedLine();
//
//			for ( int i = 0; i <= 150; i++)
//			{
//				writeCastomLine(CENTER_POS-i, CENTER_POS+i, ledTest);
//				led_Show();
//				delay(1);
//			}
//			clearLedLine();
//			for ( int i = 0; i <= 150; i++)
//			{
//				writeCastomLine(CENTER_POS-i, CENTER_POS+i, ledTest);
//				led_Show();
//				delay(1);
//			}
//			clearLedLine();
//			for ( int i = 0; i <= 150; i++)
//			{
//				writeCastomLine(CENTER_POS-i, CENTER_POS+i, ledTest);
//				led_Show();
//				delay(1);
//			}
//
//
//	// END_CODE*******************************
//			HAL_GPIO_TogglePin(led_GPIO_Port, led_Pin);
	}
}
//--------------------------------------------------------------------

void fillRainbow(uint8_t val)
{

int c = 5000;
	//rgb rgbColor;
	hsv8  col = {1,255,val};
	uint8_t h = 1;
while (c)
{
	h++;
	col.hue = h;
	for ( int i = 0; i < LED_COUNT; i++ )
	{
		//HSVtoRGB_360(&rgbColor.r, &rgbColor.g, &rgbColor.b, i * 360 / LED_COUNT, 255, val);
		col.hue++;
		//rgbColor = setHSV(i * 255 / LED_COUNT, 255, val);
		setPixHsv(&col, i);
		//setPixRgb(&rgbColor, i);

	}
	randomStar();
	delay (20);
	ledShowSync();
	c--;
}
}
//----------------------------------------------------------------------
rgb getRandomColor()
{
	rgb pix;
	//srand(HAL_GetTick());
	pix.r = rand() % (255);
	pix.g = rand() % (255);
	pix.b = rand() % (255);
	return pix;
}
hsv8 getRandomColorh()
{
	hsv8 rez;
	rez.h = rand() % (255);
	rez.s = 255;
	rez.v = rand() % (255);
	return rez;
}
//----------------------------Эффекты-------------------------------------
void pixelFill()
{
	clearLedLine();
	srand(HAL_GetTick());
	hsv8 colh;
	int pos = LED_COUNT-1;

	while(pos+1)
	{
		colh.h = rand() % (255);
		colh.s = 255;
		colh.v = 150;
		for(int i = 0; i <= pos; i++)
		{
			if (i)setPixRgb(&black, i-1);
			setPixHsv(&colh, i);
			setPixHsv(&colh, i+1);
			setPixHsv(&colh, i+2);
			//randomStar();
			ledShowSync();
			delay(1);
		}
		pos -= 3;
	}
}
//------------------------------------------------------------------------
void randomize()
{
	clearLedLine();
	srand(HAL_GetTick());
	int timer = 1000;
	while(timer)
	{
		int pos = rand() % (300);
		hsv8 col = getRandomColorh();
		setPixHsv(&col, pos);
		timer--;
		pos = rand() % (300);
		setPixHsv(&hsvBlack, pos);
		ledShowSync();
		delay(10);
	}
}
//------------------------------------------------------------------------
void boom (boomData* data )
{
	if (++data->step <= data->size/2)
	{
		hsvSetPixel(data->color, data->pos+data->step);
		hsvSetPixel(data->color, data->pos-data->step);
		randomStar();
	}
	hsvDecreaseCastomLineBright(data->pos - data->size/2, data->pos + data->size/2, 15);
}
//--------------------------огоньки на перегонки--------------------------
int repeatCicls = 1000;
void resetRuningLight(RuningPixel* pix)
{
	pix->color = getRandomColorh();
	pix->color.v = 100;
	pix->ms = rand() % 200;
	pix->pos = 0;

}
void RuningLites(void)
{
	const int col = 25;
	RuningPixel pix[col];
	bool changed = false;
	repeatCicls = 20000;
	srand(HAL_GetTick());
	hsvClear();
	int now = HAL_GetTick();
	for (int i = 0; i < col; i++)
	{
		resetRuningLight(&pix[i]);
		pix[i].lastTime = now;
	}
	while (repeatCicls)
	{
		now = HAL_GetTick();
		for (int i = 0; i < col; i++)
		{
			if ((now - pix[i].lastTime) > pix[i].ms)
			{
				pix[i].lastTime = now;
				hsvSetPixel(pix[i].color, pix[i].pos);
				hsvSetPixel(hsvBlack, pix[i].pos-1);
				if ( ++pix[i].pos >= LED_COUNT) resetRuningLight(&pix[i]);
				//if (pix[i].color.v) pix[i].color.v--; //уменьшение яркости с каждым шагом
				changed = true;
				if (repeatCicls) repeatCicls--;
			}
		}
		hsvSetPixel(hsvBlack, LED_COUNT-1);
		if (changed) hsvShowSinc();
		changed = false;

	}

}
//------------------------------------------------------------------------
/* огоньки бегущиес рандомных мест,  в рандомную сторону, с рандомной скоростью,
 * с рандомным цветом. Изменяющие на ходу цвет и теряющие яркость
 */
void resetTravelerPixel(TravelerPixel* pix)
{
	pix->color = getRandomColorh();
	pix->ms = rand() % 50;
	pix->pos = rand() % 300;
	pix->side = (rand() % 2);
	if ( !pix->side ) pix->side = -1;
}
void TravelingPixels(void)
{
	const int col = 35;
	TravelerPixel pix[col];
	bool changed = false;
	repeatCicls = 50000;
	srand(HAL_GetTick());
	hsvClear();
	int now = HAL_GetTick();
	for (int i = 0; i < col; i++)			//заполнение случайностями
	{
		resetTravelerPixel(&pix[i]);
		pix[i].lastTime = now;
	}
	while (repeatCicls)
	{
		now = HAL_GetTick();
		for (int i = 0; i < col; i++)
		{
			if ((now - pix[i].lastTime) > pix[i].ms)
			{
				pix[i].lastTime = now;
				hsvSetPixel(pix[i].color, pix[i].pos);			//новый шаг
				hsvSetPixel(hsvBlack, pix[i].pos-pix[i].side);	//удаление старого
				pix[i].pos += pix[i].side;						// смещение на шаг в нужную сторону
				if ( (pix[i].pos ) >= LED_COUNT) resetTravelerPixel(&pix[i]); 	//если дошел до конца ленты
				if ( (pix[i].pos ) < 0) resetTravelerPixel(&pix[i]);			//если дошел до начала ленты
				if (pix[i].color.v) pix[i].color.v--; 			//уменьшение яркости с каждым шагом
				else resetTravelerPixel(&pix[i]);				//если погас совсем сброс
				pix[i].color.h++;								//меняем цвет
				changed = true;
				if (repeatCicls) repeatCicls--;
			}
		}
		hsvSetPixel(hsvBlack, LED_COUNT-1);						//
		hsvSetPixel(hsvBlack, 0);								//гасим первый и последний диод чтоб не светились
		if (changed) hsvShowSinc();								//орисовка
		changed = false;
	}
}
//---------------------------------------------------------------------------------------------
void mentovshina()
{
	int delay1 = 100;
	int delay2 = 500;
	int half = LED_COUNT/2;
	rgb red = {200,0,0};
	rgb blue = {0,0,200};
//	rgb black = {0,0,0};

	clearLedLine();
	for(int j = 0; j <5;j++)
	{
	for ( int i = 0; i < 3; i++)
	{

		writeCastomLine(half, LED_COUNT-1, red);
		ledShowSync();
		delay(delay1);
		clearLedLine();
		ledShowSync();
		delay(delay1);
	}
	for ( int i = 0; i < 3; i++)
	{

		writeCastomLine(0, half, blue);
		ledShowSync();
		delay(delay1);
		clearLedLine();
		ledShowSync();
		delay(delay1);
	}
	}
	for ( int i = 0; i < 10; i++)
	{
		clearLedLine();
		writeCastomLine(half, LED_COUNT-1, red);
		ledShowSync();
		delay(delay2);
		clearLedLine();
		writeCastomLine(0, half, blue);
		ledShowSync();
		delay(delay2);
	}
}
//---------------------------------------------------------------------------------------------
void starsFlash(int col)
{
	clearLedLine();
	const int del = 30;
	hsv8 pixel = {0,1,250};

  for ( int i = 0; i < col; i ++)
  {
	  randomStar();
	  delay(del);
	  decreaseLineBright(50);
	  ledShowSync();
  }
  while ( decreaseLineBright(50) ) delay(del);
}
//----------------------------------------------------------------------------------------------
void randomStar()
{
	hsv8 pixel = {0,1,250};
	setPixHsv(&pixel, rand() % 299);
}
void randomStar2()
{
	hsv8 pixel = {0,1,250};
	rgb p = setHSV(pixel.h, pixel.s, pixel.v);
	setColorInBuffByBytes(p.r, p.g, p.b, rand() % 299);
	//setPixHsv(&pixel, rand() % 299);
}

// червяк ползет,   авария столкновение с взрывом, вспышки(аля звезды) с возможностью наложения другим эфектам
// пинг понг одномерный ), wow со сдвигом или по всей ленте, дышащая лента
