/*
 * uartFunctions.h
 *
 *  Created on: Jan 29, 2021
 *      Author: 123
 */


/*	командаПК	запросМК	ответПК			ответМК		описание
 * ___________________________________________________________________
 * 	SHOW		------		-----			OK		отрисовать буфер
 *  WRPX>>>ADRS<<<uint16>>>COLR<<<3*byte>>>OK		записать в буфер пиксель по оадресу
 * 	RDPX		ADRS		uint16 адрес	OK		прочитать пиксель из буфера и отправит в уарт
 * 	WRBF		OK		BUFF[LED_COUNT*3]	OK		ПРИНЯТЬ С УАРТА И ЗАПИСАТЬ В ПОЛНЫЙ БУФЕР
 * 	RDBF							BUFF[LED_COUNT*3] отправить содержание буфера в уарт
 *	WRLN  ADR1->uint16 адрес1 ADR2->uint16 адрес2 OK принять и записать часть буфера от адрес1 до адрес2
 *	RDLN  ADR1->uint16 адрес1 ADR2->uint16 адрес2->>DATA отправить часть юуфера в уарт
 *	CLBF		------		-----			OK		очистить буфер
 *	CLLN		------		-----			OK		очистить буфер и погасить ленту
 *	LEDC		------		-----		LED_COUNT	количество светодиодов в ленте
 *	RUNx		-----		-----			OK		запуск функций встроеных run1,run2 и т д
 *	CNCT		------		-----			OK		приконектится
 */

#ifndef INC_UARTFUNCTIONS_H_
#define INC_UARTFUNCTIONS_H_



#include "main.h"
#include "ws2812.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "ws2812.h"
#include "effectsAuto.h"
#include "effects.h"


//extern uint16_t BUF_DMA[ARRAY_LEN];
extern volatile rgb ledLine[LED_COUNT];


void sendOK( void );
void uartWritePixel( void );

rgb takeColor(void);

bool uartWriteLine( void );






int takeAddr( void );




#endif /* INC_UARTFUNCTIONS_H_ */
