/*
 * karte.h
 *
 *  Created on: Nov 11, 2025
 *      Author: marcel
 */

#ifndef INKLUD_KARTE_H_
#define INKLUD_KARTE_H_

#define KOMPLET_KART_VELIKOST 52
#define max_roka 8
#include <stdint.h>

typedef struct
{
	uint8_t vrednost; // 1- 13 ---- As, Ena,Dva,Tri,Štiri,Pet,Šest,Sedem,Osem,Devet,Deset,Janez,Dama,Kralj
	uint8_t barva; // 0-3 ---- 0-križ, 1-kara, 2-src, 3-pik
} karta_t;


void CARD_init(void); //random
void karta_dve_roka(void);// vleces dve karte

//vleci
karta_t CARD_draw(void);
//VREDNOSTI IN BARVE
const char* karta_vrednost(uint8_t vrednost);
const char* karta_barva(uint8_t barva);

uint8_t karta_vrednost_crnijaka(karta_t karta); // pravilne vrednosti kart (J,D,K so 10)
uint8_t karta_save_roka(karta_t *roka); // shranjena roka

uint8_t vsota_roka_crnijaka(karta_t *roka, uint8_t stevilo_kart); // pravilno racunanje AS 1 ali 11
uint8_t preveri_crnijaka(karta_t *roka, uint8_t stevilo_kart); // cedobimo blackjack A + 10 ZMAGA
//void karta_roka_ena(void);
void CARD_draw_gui(uint8_t barva, uint8_t vrednost, int16_t x, int16_t y);
void CARD_tabela_init(void);

void TEST_cards(void);

#endif /* INKLUD_KARTE_H_ */
