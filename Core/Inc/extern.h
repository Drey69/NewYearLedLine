/*
 * extern.h
 *
 *  Created on: Nov 19, 2021
 *      Author: astra
 */

#ifndef INC_EXTERN_H_
#define INC_EXTERN_H_

typedef uint8_t byte;
typedef struct
{
	union
	{
		uint8_t r;
		uint8_t red;
	};
	union
	{
		uint8_t g;
		uint8_t green;
	};
	union
	{
		uint8_t b;
		uint8_t blue;
	};
}rgb;

typedef struct
{
	union
	{
		uint8_t h;
		uint8_t hue;
	};
	union
	{
		uint8_t s;
		uint8_t sat;
		uint8_t saturation;
	};
	union
	{
		uint8_t v;
		uint8_t val;
		uint8_t value;
	};
}hsv8;

typedef struct
{
	union
	{
		uint16_t h;
		uint16_t hue;
	};
	union
	{
		uint8_t s;
		uint8_t sat;
		uint8_t saturation;
	};
	union
	{
		uint8_t v;
		uint8_t val;
		uint8_t value;
	};
}hsv16;






#endif /* INC_EXTERN_H_ */
