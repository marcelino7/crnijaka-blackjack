/*
 * test.c
 *
 *  Created on: Jan 9, 2026
 *      Author: marcel
 */



#include <stdio.h>
#include <stdlib.h>



// --- Moduli sistemskega nivoja ---

#include "LED.h"				// podpora za delo z LEDicami
#include "kbd.h"				// podpora za delo s tipkovnico
#include "SCI.h"				// podpora za delo s serijskim vmesnikom
#include "lcd.h"				// podpora za delo z LCDjem
#include "periodic_services.h"				// podpora za delo z orodji za merjenje časa
#include "timing_utils.h"
#include "lcd_backlight.h"



// --- Moduli applikacijskega nivoja ----

#include "igrca.h"
#include "karte.h"
#include "grafika.h"
#include "slike.h"
#include "objekti.h"
#include "test.h"
#include "karte_slike.h"
#include "karte_ugui.h"






static uint8_t rand_init = 0;



result_t GAME_result(uint8_t vsota_roka_hit,uint8_t dealer_vsota, uint8_t stevilo_kart)
{
	if ( stevilo_kart == 2 && vsota_roka_hit == 21)									return RES_IGRALEC_BLACKJACK;
		else if (dealer_vsota > 21)              									return RES_IGRALEC_WIN;			//printf("[WIN] Dealer bust\r\n");
	      else if ((dealer_vsota > vsota_roka_hit) || (vsota_roka_hit > 21))  		return RES_IGRALEC_LOSE;   	//	printf("[LOSE] Dealer wins\r\n");
	            else if (dealer_vsota < vsota_roka_hit)  							return RES_IGRALEC_WIN;   	//	printf("[WIN] Player wins\r\n");
	            	else                               								return RES_PUSH ;				//   	printf("[PUSH] Draw\r\n");
}

void payout_result(result_t rezultat, uint16_t *banka,uint16_t stava)
{
	 switch(rezultat)
	 {
	 case RES_IGRALEC_BLACKJACK:
		 *banka += stava + ((stava*3)/2);
		 break;
	 case RES_IGRALEC_WIN:
		 *banka += stava*2;
		 break;
	 case RES_PUSH:
		 *banka += stava;
		 break;
	 case RES_IGRALEC_LOSE:
		//*banka -= stava;
	 default:
		 //stava izgubjena
		 break;

	 }
}


void DEMO_crnijaka_5(void) // KONCNA IGRA
{

uint8_t c;

karta_t roka[max_roka];
uint8_t stevilo_kart = 0;
uint8_t vsota_roka_hit = 0;


karta_t dealer_roka[max_roka];
uint8_t dealer_kart = 0;
uint8_t dealer_vsota = 0;
uint8_t dealer_started = 0;


ui_state_t ui_state = UI_SPLASH;
game_state_t game_state = GAME_IDLE;


uint16_t banka = 1000;
uint16_t stava = 10;

uint8_t ui_dirty = 1; //spremenljivka dirty da risemo splash samo enkrat (brezveze vsakic, flikker) // stikalo za risanje ; 1 risi 0 ne risi
uint8_t ui_dirty_roke = 0;

uint8_t showdown_step = 0;   // 0 = najprej razkrij karte, 1 = potem rezultat
uint8_t payout_done   = 0;   // da payout naredimo 1x

result_t rezultat = RES_NONE;

uint8_t prizgane = 0;
uint8_t prizgan_meni = 0;


OBJ_init();


while(1)
{

		KBD_scan();
		buttons_enum_t key = KBD_get_pressed_button();

	if (ui_state == UI_SPLASH)
	{
		if (ui_dirty)
		{
			ui_dirty = 0;

		GFX_draw_gfx_object(&splash_screen);
		GFX_draw_gfx_object(&press_any_key_sprite);
		napis_crnijaka();
		LEDs_off(0xFF);

		}
		if (key == BTN_ESC)
		{
			ui_state = UI_MENU;
			ui_dirty = 1;
			prizgan_meni = 1;

		}
		if (prizgan_meni && ui_state == UI_MENU)
		{
		    if (ui_dirty)
		    {
		        UI_draw_mainmenu();
		        ui_dirty = 0;
		    }


		    if (key == 'C')  // MIZA
		    {
		        ui_state = UI_GAME;
		        game_state = GAME_IDLE;     // pripravi logiko igre
		        ui_dirty = 1;
		        ui_dirty_roke = 1;
		        GFX_draw_gfx_object(&zacetni_ekran);
		    }
		    else if (key == 'M') // MENI (stava/banka)
		    {
		        ui_state = UI_GAME;
		        game_state = GAME_MONEY;
		        ui_dirty = 1;
		    }

		    }

		    continue; // GREMO V RENDER
		}



		// vrne pritisk
        if (key != BTN_NONE) //ce je stisnjena tipka kksna
        {
            c = ime_tipke(key); // 'c','r' itd.
        }
        	else
        {
            c = 0;
        }

        // 2) GAME INPUT
        if (c) //ce ne pritisnemo nobene tipke se nic ne zgodi
        {
        	if (c == 'C' && game_state == GAME_IDLE)
        	{


        		if (!rand_init)
        		{
                srand(HAL_GetTick());
                rand_init = 1;
        		}

            vsota_roka_hit = 0;
            stevilo_kart = karta_save_roka(roka);
            dealer_kart  = karta_save_roka(dealer_roka);
            banka -= stava;

            vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);

            printf("[PLAYER] Moja roka: %s%s | %s%s (vsota=%d)\r\n", karta_vrednost(roka[0].vrednost), karta_barva(roka[0].barva),
            														 karta_vrednost(roka[1].vrednost), karta_barva(roka[1].barva)
																	 ,vsota_roka_hit);

            printf("[DEALER] %s%s [SKRITA]\r\n", karta_vrednost(dealer_roka[0].vrednost),karta_barva(dealer_roka[0].barva));

            game_state = GAME_PLAYER;
            ui_dirty_roke = 1;
            showdown_step = 0;
            payout_done = 0;
            rezultat = RES_NONE;

            if (stevilo_kart == 2 && vsota_roka_hit == 21)
            {

                printf("[BLACKJACK] PLAYER WINS\r\n");


                dealer_vsota = vsota_roka_crnijaka(dealer_roka, dealer_kart);
                rezultat = GAME_result(vsota_roka_hit, dealer_vsota,stevilo_kart);

                game_state = GAME_OVER;
                ui_dirty = 1;
                ui_dirty_roke = 1;
                showdown_step = 0;
                payout_done = 0;

            }
        }

        // HIT
        	if (c == 'H' && game_state == GAME_PLAYER)
        	{
        		LEDs_on(0xFF);
        		HAL_Delay(50);
        		LEDs_off(0xFF);
        		if (stevilo_kart < max_roka)
        		{
                roka[stevilo_kart++] = CARD_draw();

                printf("[HIT] %s %s\r\n",
                       karta_vrednost(roka[stevilo_kart-1].vrednost),
                       karta_barva(roka[stevilo_kart-1].barva));

               // CARD_draw_gui(roka[stevilo_kart-1].barva, roka[stevilo_kart-1].vrednost, x, y);
                ui_dirty_roke = 1;
                vsota_roka_hit = 0;
                vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);

                printf("[PLAYER] vsota=%d\r\n", vsota_roka_hit);

                	if (vsota_roka_hit > 21)
                	{
                		 	 	 	 	rezultat = GAME_result(vsota_roka_hit, dealer_vsota,stevilo_kart);
                		 	 	 	 	//payout_result(rezultat, &banka, stava);
                		                game_state = GAME_OVER;
                		                ui_dirty = 1;
                		                ui_dirty_roke = 1;
                		                showdown_step = 0;
                		                payout_done = 0;
                	}
        		}
        		else
        		{
                printf("[ERROR] max_roka\r\n");
        		}
        	}
        	if(c == 'D' && game_state == GAME_PLAYER && stevilo_kart == 2) // DOUBLE --- lahko samo doublas (dvojna stava) pri dveh kartah in dobis samo eno

        		{
        		if(banka >= stava)
        		{
        			banka -= stava;
        			stava *= 2;
        		}
        		else
        		{
        			return;
        		}
        		roka[stevilo_kart++] = CARD_draw();
        		vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);
        		ui_dirty_roke = 1;

        		printf("DOUBLE | karta %s | vsota%d\r\n",karta_vrednost(roka[stevilo_kart-1].vrednost),vsota_roka_hit);

        			if (vsota_roka_hit > 21)
        			{
        			printf("BUST");
        			game_state = GAME_OVER;
        			payout_done = 0;
        			}
        		else
        		{
        			game_state = GAME_DEALER;
        			dealer_started = 0;
        			ui_dirty_roke = 1;

        		}
        	}

        // STAND -> prehod v dealer stanje
        if (c == 'S' && game_state == GAME_PLAYER)
        {

            printf("[STAND] PLAYER vsota=%d\r\n", vsota_roka_hit);
            game_state = GAME_DEALER;
            dealer_started = 0;   // da se dealer init izvede enkrat
            ui_dirty_roke = 1;
            showdown_step = 0;
            payout_done = 0;

        }
        if(c == 'M' && game_state == GAME_IDLE )
            	{

            		printf("BANKA : %d STAVA : %d ", banka,stava);
            		game_state = GAME_MONEY;
            		ui_dirty = 1;
            		ui_dirty_roke = 0;

            	}
    	if(c == 'R') //RESET vse postavimo na 0 in lahko zacnemo z nova /CARD init ne  klicemo znova  ker potem nebo random
    			{

    				printf("RESET");
    				vsota_roka_hit = 0;
    				stevilo_kart = 0;
    				dealer_kart = 0;
    				dealer_vsota = 0;
    				game_state = GAME_IDLE;
    				dealer_started = 0;
    				ui_dirty_roke = 1;
    				ui_dirty = 1;
    				rezultat = RES_NONE;
    				prizgane = 0;

    			}

    }
     if(game_state == GAME_MONEY)
     {

    	 if(c == 'D') // +10
    	 {
    		 stava += 10;
    		 banka -= 10;
    		 printf("Stava = %d Banka =%d", stava,banka);
    		 ui_dirty = 1;
    	 }
    	 if(c == 'S') //-10
    	 {
    		 if (stava>10)
    		 {
    		 printf("Stava = %d Banka =%d", stava,banka);
    		 stava -= 10;
    		 banka += 10;
    		 ui_dirty = 1;
    		 }
    	 }
    	 if(c == 'H') //+25
    	 {
    		 stava+=25;
    		 banka-=25;
    		 printf("Stava = %d Banka =%d", stava,banka);
    		 ui_dirty = 1;
    	 }
    	 if(c == 'M') //-25
        	 {
    		 if(stava>25)
    		 {

        		 stava-=25;
        		 banka+=25;
        		 printf("Stava = %d Banka =%d", stava,banka);
        		 ui_dirty = 1;
        	 }
     }
    	 if(c == 'C') // confirmi
    	 {
    		 printf("Stava = %d OKEJ PRIPRAVLJENI", stava);
    		 game_state = GAME_IDLE;
    		 ui_dirty = 1;
    		 ui_dirty_roke = 1;
    	 }
    	 goto RENDER;
     }

    // 2) DEALER
    if (game_state == GAME_DEALER)
    {
        // init dealerja samo enkrat
        if (!dealer_started)
        {
            dealer_started = 1;

            dealer_vsota = vsota_roka_crnijaka(dealer_roka, dealer_kart);

            printf("[DEALER START] %s %s   (vsota=%d)\r\n",
            		karta_vrednost(dealer_roka[1].vrednost),
					karta_barva(dealer_roka[1].barva),
                    dealer_vsota);
        }


        // dealer vleče, dokler <17, ampak po 1 karto na iteracijo
        static uint32_t dealer_tmr = 0;

        if (HAL_GetTick() - dealer_tmr < 1100) {
            // še ne, počakaj
        } else {
            dealer_tmr = HAL_GetTick();


        if (dealer_vsota < 17)
        {
            if (dealer_kart < max_roka)
            {
                dealer_roka[dealer_kart++] = CARD_draw();
                dealer_vsota = vsota_roka_crnijaka(dealer_roka, dealer_kart);
                ui_dirty_roke = 1;

                printf("[DEALER HIT] %s %s  (vsota=%d)\r\n",
                       karta_vrednost(dealer_roka[dealer_kart-1].vrednost),
                       karta_barva(dealer_roka[dealer_kart-1].barva),
                       dealer_vsota);
            }
            else
            {
                printf("[DEALER] max_roka\r\n");
                game_state = GAME_OVER;
                ui_dirty_roke = 1;
            }
        }
        else
        {
            // dealer konča // IZPISE rezultat

           rezultat = GAME_result(vsota_roka_hit, dealer_vsota,stevilo_kart);
           // payout_result(rezultat, &banka, stava);

             printf("[DEALER STAND] vsota=%d\r\n", dealer_vsota);
               switch(rezultat)
               {
               case RES_IGRALEC_WIN:						printf("[WIN] Player wins\r\n"); 		break;
               case RES_IGRALEC_LOSE :         				printf("[LOSE] Dealer wins\r\n"); 		break;
               case RES_IGRALEC_BLACKJACK:  				printf("[BLACKJACK] Player wins\r\n");  break;
               case RES_PUSH: 							    printf("[PUSH] Draw\r\n"); 				break;
               default: break;


               }

           	game_state = GAME_OVER;
              // ui_dirty = 1;
               ui_dirty_roke = 1;
               showdown_step = 0;
               payout_done = 0;

        }
    }

}


    RENDER:
	if(game_state == GAME_MONEY && ui_dirty)
	    {

	  		UI_draw_money_menu(banka, stava);

	    	ui_dirty = 0;
	    }
	if (game_state == GAME_OVER && ui_dirty_roke)
	{
	    if (showdown_step == 0)
	    {
	        // razkrij karte
	        UI_draw_player_roka(roka, stevilo_kart);
	        UI_draw_dealer_roka(GAME_OVER, dealer_roka, dealer_kart);
	        UI_denar(banka, stava);
	        ukazi();
	        napis_sestevanje(game_state,vsota_roka_hit,dealer_vsota);

	        ui_dirty_roke = 0;
	        showdown_step = 1;      // naslednjič pokaži rezultat
	        ui_dirty_roke = 1;      // sproži naslednji frame
	    }
	    else
	    {
	        // 2) šele zdaj payout + rezultat
	        if (!payout_done)
	        {
	            payout_result(rezultat, &banka, stava);
	            payout_done = 1;
	        }

	        UI_rezultat(rezultat);
	        ui_dirty_roke = 0;
	        if(!prizgane && rezultat == (RES_IGRALEC_WIN||RES_IGRALEC_BLACKJACK))
	         	{
	         		LED_blackjack_animacija();
	         		prizgane = 1;
	         	}

	    }
	}
	else if (ui_dirty_roke)
	{
	    UI_draw_player_roka(roka, stevilo_kart);
	    UI_draw_dealer_roka(game_state, dealer_roka, dealer_kart);
	    UI_denar(banka, stava);
	    ukazi();
	    napis_sestevanje(game_state,vsota_roka_hit,dealer_vsota);
	    ui_dirty_roke = 0;
	}
}
}

