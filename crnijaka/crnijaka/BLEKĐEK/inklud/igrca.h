/*
 * igrca.h
 *
 *  Created on: Nov 11, 2025
 *      Author: marce
 */

#ifndef IGRCA_H_
#define IGRCA_H_
#include <stdint.h>
#include <stm32g4xx_hal.h>

typedef enum
{
	KBD_NONE,
	KBD_START, //START/DEAL
	KBD_HIT,
	KBD_STAND,
	KBD_DOUBLE,
	KBD_MONEY,
	KBD_RESET,

}	kbd_enum_t;

uint8_t ime_tipke(buttons_enum_t b);

void test_kbd(void);
void TEST_one_button(void);

#endif /* IGRCA_H_ */
