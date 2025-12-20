/*
 * new_effects.c
 *
 *  Created on: Dec 20, 2025
 *      Author: Dron
 */
#include "new_effects.h"

extern uint8_t readyLineFlag;

void snow_effect(uint32_t time_ms)
{
	const int snowflakeCount = 12;
	uint nowTime = HAL_GetTick();
	srand(nowTime);

	uint32_t endTime = nowTime + time_ms;
	const uint framePause = 20;
	uint lastFrameTime = nowTime;
	Snowflake snowflakeLeft[snowflakeCount];
	Snowflake snowflakeRight[snowflakeCount];


	int lineCenter = LED_COUNT / 2;


	// заливаем массивы снежинками с рандомными данными
	for(int i = 0; i < snowflakeCount; i++){
		fillRandomSnowflake(&snowflakeLeft[i], lineCenter, left, nowTime);
		fillRandomSnowflake(&snowflakeRight[i], lineCenter, right, nowTime);
	}

	hsv8 pixel = {{0}, {1}, {250}};

	while(endTime + time_ms >= nowTime)
	{
		clearLedLineBuf();
		nowTime = HAL_GetTick();
		for(int i = 0; i < snowflakeCount; i++)
		{

			if(snowflakeLeft[i].lastTime + snowflakeLeft[i].speed <= nowTime)
			{
				pixel.value =  snowflakeLeft[i].bright;
				if(--snowflakeLeft[i].pos < 0)
				{
					fillRandomSnowflake(&snowflakeLeft[i], lineCenter, left, nowTime);
				}

				snowflakeLeft[i].lastTime = nowTime;
			}

			if(snowflakeLeft[i].pos <= lineCenter)
			{
				setPixHsv(&pixel, snowflakeLeft[i].pos);
			}

			if(snowflakeRight[i].lastTime + snowflakeRight[i].speed <= nowTime)
			{
				pixel.value = snowflakeRight[i].bright;

				if(++snowflakeRight[i].pos >= LED_COUNT - 1)
				{
					fillRandomSnowflake(&snowflakeRight[i], lineCenter, right, nowTime);
				}

				snowflakeRight[i].lastTime = nowTime;
			}
			if(snowflakeRight[i].pos >= lineCenter)
			{
				setPixHsv(&pixel, snowflakeRight[i].pos);
			}

		}

		if(lastFrameTime + framePause <= nowTime)
		{
			ledShowSync();
			while(readyLineFlag);

			lastFrameTime = nowTime;
		}

	}



}

void fillRandomSnowflake(Snowflake* snowflake, int lineLenght, LineSide side, uint lastTime)
{
	int sign = 1;
	if(side == right)
	{
		sign = -1;
	}
	snowflake->bright = rand() % 80;
	snowflake->pos = (rand() % lineLenght) + (lineLenght * sign); // пусть появляются за пределами
	snowflake->speed = 80 + rand() % 140;  // 30 + (0..70) = 30..100
	snowflake->side = side;
	snowflake->lastTime = lastTime;
}




