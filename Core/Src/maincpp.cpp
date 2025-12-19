/*
 * maincpp.cpp
 *
 *  Created on: 23 нояб. 2021 г.
 *      Author: AnderyP
 */

#include <Line.hpp>
#include "maincpp.hpp"
#include "main.h"
#include "ws2812.h"

#include <array>
using namespace std;
array<int, 5> arrcpp;

extern uint8_t readyLineFlag;
extern volatile hsv8 hsvLine[LED_COUNT];
const int Num_Stars = 5;

Line line(LED_COUNT);
void init()
{
	//-----------------------------------texting cpp from here------------------
/*
	array arrcpp = {1,1,1,1,1};
	for ( auto &elelment:arrcpp )
	{
		elelment = 111;
	}
*/


	//-----------------------------------texting cpp to here--------------------

	line.hsvLeds = (hsv8*)&hsvLine[0];
	line.hsvClearLine();

}

void loop()
{
	Star st[Num_Stars];
	for ( int i = 0; i < Num_Stars; i++)
		{
			st[i].pos = rand() % LED_COUNT;
			st[i].state = 0;
		}
	line.stars = st;
	readyLineFlag = 0;
	line.starsCount = Num_Stars;

	const int effCount = 5;
	int eff = 1;			//эффекты от 1 до effCount включительно
	while (true)
	{
		if (but1()) if (++eff > effCount) eff = 0;
		if (but2()) if (--eff == 0) eff = effCount;

		switch (eff)
		{
		case 1:

			break;
		}



	blowEffect(5, 1000);
	}
}
//--------------------------------------------------------------------

void blowEffect(int num, int count)
{
	BlowData blows[num];
	line.fillLineRainbow(100);
	const int waitMs = 25;
	for ( int i = 0; i < num; i++)
	{
		blows[i] = *line.generateBlowData();
	}
	while (count)
	{
		line.hsvRainbowColorChange();
		for ( int i = 0; i < num; i++)
		{
			if ( ! line.blow2d(&blows[i]))
				{
					//delete &blows[i];
					//blows[i] = *line.generateBlowData();
					line.resetBlowData(&blows[i]);
					if (!count--) return;
				}
		}
		line.starsSetReset(Num_Stars);
		hsvShowSinc();
		delay(waitMs);
	}
	for ( int i = 0; i < num; i++)
	{
		delete &blows[i];
	}
}
//--------------------------------------------------------------------
bool but1(){ return !HAL_GPIO_ReadPin(button_GPIO_Port, button_Pin); }
bool but2(){ return !HAL_GPIO_ReadPin(button2_GPIO_Port, button2_Pin); }
