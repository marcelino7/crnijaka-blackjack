/*
 * ukazi.h
 *
 *  Created on: Jan 12, 2026
 *      Author: marcel
 */

#ifndef INKLUD_KARTE_UGUI_H_
#define INKLUD_KARTE_UGUI_H_

#include <stdint.h>
#include "test.h"
#include "karte.h"

void UI_draw_dealer_roka(game_state_t game_state,karta_t *dealer_roka, uint8_t dealer_kart);
void UI_draw_money_menu(uint16_t banka, uint16_t stava);
void UI_draw_player_roka(karta_t *roka, uint8_t stevilo_kart);
void UI_rezultat(result_t rez);
void UI_denar(uint16_t banka, uint16_t stava);
void ukazi(void);
void napis_sestevanje(game_state_t game,uint16_t vsota,uint16_t vsota_dealer);
void UI_draw_mainmenu(void);
void LED_blackjack_animacija(void);

#endif /* INKLUD_KARTE_UGUI_H_ */
