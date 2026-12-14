/*
 * igrca.c
 *
 *  Created on: Nov 11, 2025
 *      Author: marcel


 IGRICA BLACKJACK - igra na srečo kdo pride bližje številki 21
  	  	  KRATEK OPIS IGRE
 Igralec stavi poljubno število žetonov oziroma "denarja". Razdelijo se karte.
 Najprej 1 karta igralcu, potem ena hiši nato zopet igralcu(vse karte odprte)
 in še ena zaprta karta dealerju oz. hiši. Igralec dobi naslednje možnosti:
 HIT, STAY, DOUBLE, SPLIT(v primeru dveh istih kart).Karte se razdelijo glede
 na izbrano potezo. Zmaga tisti kdor pride bližji vsoti 21. Če dobiš več kot 21
 izgubis oziroma BUST. Če igralec dobi 21 v prvih dveh kartah se izpiše BLACKJACK,
 ki se izplača 3 proti 2.   VSO SREČO :) ;)
 */

// OSNOVNI KNJIZNICI
#include <stdio.h>
#include <stdlib.h>
// MODULI SISTEMSKI NIVO
#include "LED.h"				// podpora za delo z LEDicami
#include "kbd.h"				// podpora za delo s tipkovnico
#include "SCI.h"				// podpora za delo s serijskim vmesnikom
#include "lcd.h"				// podpora za delo z LCDjem
#include "periodic_services.h"	// podpora za delo z orodji za merjenje časa
#include "timing_utils.h"
#include "buf.h"
#include <stm32g4xx_hal.h>
#include "igrca.h"
// MODULI APLIKACIJSKI NIVO
//#include "slike.h"
//#include "objekti.h"
//#include "igrca.h"



		static kbd_enum_t map_kbd_input(void) // mapiranje tipkovnice da lahko delam na vec ekranih ,kjer vsaka tipka dela drugo stvar
		{
			buttons_enum_t a = KBD_get_pressed_button();

			switch(a)
			{
			case BTN_OK: 	 return KBD_START; //START/DEAL
			case BTN_UP:	 return KBD_HIT; //HIT
			case BTN_DOWN:	 return KBD_MONEY;
			case BTN_RIGHT:	 return KBD_STAND;
			case BTN_LEFT: 	 return KBD_DOUBLE;
			case BTN_ESC: 	 return KBD_RESET;
			default:		 return KBD_NONE;


			}
		}

		uint8_t ime_tipke(buttons_enum_t b)
		{
			switch(b)
			{
			case BTN_OK: 	 return 'C'; //zacni
			case BTN_UP:	 return 'H'; //HIT
			case BTN_DOWN:	 return 'M';//money
			case BTN_RIGHT:	 return 'S';//Stand
			case BTN_LEFT: 	 return 'D';//double
			case BTN_ESC: 	 return 'R';//reset
			default:		 return 0;

			}
		}

	void TEST_one_button(void) //TESTIRANJE SAMO ENE TIPKE
	{

		KBD_scan();
		kbd_enum_t a = map_kbd_input();

	   if(a != KBD_NONE )
	   {
		   printf("tipka %d\r\n",a);
	}
	}

	void TEST_button_ime(void) //ALI SE IZPISE IME
	{
		KBD_scan();
		buttons_enum_t b;
		while((b = KBD_get_pressed_button())!= BTN_NONE)
		{
			printf("Tipka %d\r\n", ime_tipke(b));
		}

	}





