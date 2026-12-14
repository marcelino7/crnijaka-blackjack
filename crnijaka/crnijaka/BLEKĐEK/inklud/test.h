/*
 * test.h
 *
 *  Created on: Jan 9, 2026
 *      Author: marcel
 */

#ifndef INKLUD_TEST_H_
#define INKLUD_TEST_H_

#include <stdint.h>

typedef enum
{
	GAME_IDLE,
	GAME_PLAYER,
	GAME_DEALER,
	GAME_OVER,
	GAME_REVEAL,
	GAME_MONEY,

} game_state_t;

typedef enum
{
	UI_SPLASH,
	UI_MENU,
	UI_GAME,

} ui_state_t;

typedef enum
{
	RES_NONE,
	RES_IGRALEC_WIN,
	RES_IGRALEC_LOSE,
	RES_IGRALEC_BLACKJACK,
	RES_DOUBLE,
	RES_PUSH

} result_t;


void test_karte_SCI(void);
void DEMO_crnijaka_2(void);
void DEMO_crnijaka_3(void);
void DEMO_crnijaka_4(void);
void DEMO_crnijaka_5(void);

extern uint8_t dvojna_pending;
extern uint8_t vsota_roka_hit;
extern uint8_t prizgane;
#endif /* INKLUD_TEST_H_ */
