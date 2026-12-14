/*
 * ukazi.c
 *
 *  Created on: Jan 12, 2026
 *      Author: marcel
 */

#include <karte_ugui.h>
#include "SCI.h"
#include "karte.h"
#include <stdio.h>
#include "grafika.h"
#include "objekti.h"
#include "kbd.h"
#include "test.h"
#include "karte_slike.h"
#include "LED.h"

#define igralec_x 100
#define igralec_y 130

#define dealer_x 100
#define dealer_y 10

#define razmak 30

#define pozicija_y 80
#define pozicija_x 130


 void UI_draw_karta_zadnja_stran(int16_t x, int16_t y){

 GFX_display_image_object(&karta_zadnja_stran_slika, x, y);
}
 void napis_win()
 {

	UG_SetForecolor(C_DARK_GOLDEN_ROD);
 	UG_FontSelect(&FONT_24X40);
 	UG_SetBackcolor(C_BLACK);
 	UG_PutString(pozicija_x-100,pozicija_y,"PLAYER WIN");

 }
 void napis_crnijaka(void)
 {



	UG_SetForecolor(C_DARK_GOLDEN_ROD);
 	UG_FontSelect(&FONT_24X40);
 	UG_SetBackcolor(C_BLACK);
 	UG_PutString(pozicija_x-80,pozicija_y-50,"BLACKJACK");



 }
 void napis_lose(void)
  {

 	UG_SetForecolor(C_DARK_GOLDEN_ROD);
  	UG_FontSelect(&FONT_24X40);
  	UG_SetBackcolor(C_BLACK);
  	UG_PutString(pozicija_x-100,pozicija_y,"PLAYER LOSE");
  };

 void napis_draw(void)
  {

 	UG_SetForecolor(C_DARK_GOLDEN_ROD);
  	UG_FontSelect(&FONT_24X40);
  	UG_SetBackcolor(C_BLACK);
  	UG_PutString(pozicija_x-110,pozicija_y,"PUSH [DRAW]");
  };
 void napis_sestevanje(game_state_t game,uint16_t vsota,uint16_t vsota_dealer) //DA NAM NI TREBA TAKO HITROSESTEVATI
 {
	 UG_SetForecolor(C_DARK_GOLDEN_ROD);
	 UG_FontSelect(&FONT_10X16);
	 UG_SetBackcolor(C_BLACK);


	 char buf[16];
	 sprintf(buf, "%u", vsota);
	 UG_PutString(290,210,buf);

	 if(game == GAME_PLAYER) //KO IGRAMO MI
	 {
		 UG_PutString(290,10,"?");
	 }
	 else
	 {
		 sprintf(buf, "%u", vsota_dealer);
		 UG_PutString(290,10,buf);
	 }
 }
 void UI_draw_mainmenu(void) //MAIN MENU MENI
 {
     GFX_draw_gfx_object(&zacetni_ekran);

     UG_FontSelect(&FONT_12X20);
     UG_SetForecolor(C_RED);
     UG_SetBackcolor(C_WHITE);

     UG_PutString(30, 55,  "DESNO NAPREJ NA MIZO");
     UG_PutString(50, 210,  "LEVO DENARNI MENI");
     UG_FontSelect(&FONT_24X40);
     UG_SetForecolor(C_GOLDEN_ROD);
     UG_SetBackcolor(C_BLACK);
     UG_PutString(80, 10,  "CASINO");

     GFX_display_image_object(&gambling_meme_slika, 80, 87);
 }
 void UI_draw_player_roka(karta_t *roka, uint8_t stevilo_kart) //IZRIS PLAYERJEVE ROKE
{

    GFX_draw_gfx_object(&zacetni_ekran);

    for (uint8_t i = 0; i < stevilo_kart; i++)
    {
        int16_t x = igralec_x + i * razmak;
        int16_t y = igralec_y;

        CARD_draw_gui(roka[i].barva, roka[i].vrednost, x, y);
    }
}
 void UI_draw_dealer_roka(game_state_t game_state,karta_t *dealer_roka, uint8_t dealer_kart) //IZRIS DEALERJEVE ROKE
 {
 	 for(uint8_t i = 0; i < dealer_kart; i++)
 	 {
 		 int16_t x = dealer_x + i * razmak;
 		if (game_state == GAME_PLAYER && i == 0)
 			UI_draw_karta_zadnja_stran(x,dealer_y); //ZAKRITA KARTA
 		else
 			CARD_draw_gui(dealer_roka[i].barva, dealer_roka[i].vrednost, x, dealer_y); //ODKRITA KARTA
 	 }
 }
 void UI_draw_money_menu(uint16_t banka, uint16_t stava)
 {
     GFX_draw_gfx_object(&zacetni_ekran); // zacetni ekran

     UG_FontSelect(&FONT_8X12);

     UG_SetForecolor(C_GOLDEN_ROD); //ŽETONI
     UG_SetBackcolor(C_RED);
     UG_FillCircle(30, 45, 20, C_RED);
     UG_PutString(25, 35, "5");

     UG_SetForecolor(C_GOLDEN_ROD);		 //ŽETONI
     UG_SetBackcolor(C_GREEN);
     UG_FillCircle(30, 95, 20, C_GREEN);
     UG_PutString(20, 85, "10");

     UG_SetForecolor(C_GOLDEN_ROD); //ŽETONI
     UG_SetBackcolor(C_BLUE);
     UG_FillCircle(30, 145, 20, C_BLUE);
     UG_PutString(20, 135, "25");

     UG_SetForecolor(C_GOLDEN_ROD); //ŽETONI
     UG_SetBackcolor(C_BLACK);
     UG_FillCircle(30, 195, 20, C_BLACK);
     UG_PutString(18, 185, "100");

     UG_FontSelect(&FONT_12X20);


     char buf[16];

     //MENI ZA DENAR

     sprintf(buf, "BANKA: %u", banka);
     UG_PutString(60, 80, buf);

     sprintf(buf, "STAVA: %u", stava);
     UG_PutString(60, 110, buf);

     UG_PutString(60, 150, "D = +10   S = -10");
     UG_PutString(60, 180, "C = POTRDI");
 }


 void UI_rezultat(result_t rez) // GUI ZA REZULTATE //WIN LOSE IPD
 {
	 switch(rez)
	 {

	 case RES_IGRALEC_BLACKJACK: 	napis_crnijaka(); break;
	 case RES_PUSH:					napis_draw(); break;
	 case RES_IGRALEC_LOSE:			napis_lose(); break;
	 case RES_IGRALEC_WIN: 			napis_win(); break;
	 default: break;
 }
 }

void UI_denar(uint16_t banka, uint16_t stava) //NA EKRAN IZPISE BANKA IN STAVA
{
	 	 UG_SetForecolor(C_DARK_GOLDEN_ROD);
		 UG_FontSelect(&FONT_10X16);
		 UG_SetBackcolor(C_BLACK);

		 char buf[16];
		 sprintf(buf, "BANKA:%u", banka);
		 UG_PutString(5,5,buf);

		 sprintf(buf, "STAVA:%u", stava);
		 UG_PutString(5,20,buf);

}
void ukazi(void) //PRIKAZI UKAZE NA EKRANU
{
		UG_SetForecolor(C_GRAY);
	 	UG_FontSelect(&FONT_8X12);
	 	UG_SetBackcolor(C_BLACK);
	 	UG_PutString(5,227,"Smeri neba + Middle + Left");
	 	UG_PutString(5,160,"S-Deal");
	 	UG_PutString(5,170,"N-Hit");
	 	UG_PutString(5,180,"E-Stand");
	 	UG_PutString(5,190,"W-Double");
	 	UG_PutString(5,200,"M-Money");
	 	UG_PutString(5,210,"L-Reset");
}

void LED_blackjack_animacija(void) //ANIMACIJA ZA ZMAGO LEDICE
	{
	    const uint8_t vzorec[] =
	    {
	        0b10000001, //VZOREC LEDICESE PRIZIGAJO OD UZUNAJ NOTR IN NAZAJ
	        0b01000010,
	        0b00100100,
	        0b00011000,
			0b00100100,
			0b01000010,
			0b10000001,

	    };

	    for (int k = 0; k < 3; k++) // ponovi 3x
	    {
	        for (int i = 0; i < 8; i++)
	        {
	            LEDs_write(vzorec[i]);
	            HAL_Delay(60);
	        }
	    }

	    LEDs_write(0x00); // vse ugasni
	}
