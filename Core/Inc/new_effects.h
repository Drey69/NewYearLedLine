/*
 * effects.h
 *
 *  Created on: Jan 29, 2021
 *      Author: 123
 */

#ifndef INC_EFFECTS_H_
#define INC_EFFECTS_H_

#define MAX_BRIGHT 100

#ifdef __cplusplus
extern "C" {
#endif

#include "ws2812.h"
#include "main.h"

#include "stdint.h"
#include <stdbool.h>
#include "extern.h"

typedef enum
{
	left,
	right
} LineSide;

typedef struct
{
	LineSide side;
	int pos;
	int speed;
	int bright;
	uint lastTime;
} Snowflake;

void fillRandomSnowflake(Snowflake* snowflake, int lineLenght, LineSide side, uint lastTime);



#ifdef __cplusplus
}
#endif

#endif /* INC_EFFECTS_H_ */
