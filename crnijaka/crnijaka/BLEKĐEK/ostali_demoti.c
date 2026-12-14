/*
 * ostali_demoti.c
 *
 *  Created on: Jan 20, 2026
 *      Author: marcel

void test_karte_SCI(void)
{
	uint8_t c;
	if(SCI_is_RX_buffer_not_empty())
	{
	   SCI_RX_buffer_get_byte(&c);
	   if(c == 'C')
	   {
		   karta_t karta = CARD_draw();
				printf("Karta: vrednost=%d barva%d \r\n", karta.vrednost, karta.barva);
	   }
	}

}


void DEMO_crnijaka(void)
{
	uint8_t aktivna_igra = 0;
	uint8_t c;
	SCI_send_string("Vleci karte z C, Reset z R \r\n");

	while(1)
	{


		if(SCI_is_RX_buffer_not_empty())
		{
			SCI_RX_buffer_get_byte(&c);
			if (c == 'C' && !aktivna_igra)
			{
				karta_dve_roka();
			}
			else if(c == 'R')
			{
				CARD_init();
				printf("RESETIRAN");
			}
		}
	}
}
void DEMO_crnijaka_2(void)
{

uint8_t dealer_started = 0;
karta_t roka[max_roka];
uint8_t c;
uint8_t stevilo_kart = 0;
uint8_t vsota_roka_hit = 0;
karta_t dealer_roka[max_roka];
uint8_t dealer_kart = 0;
uint8_t dealer_vsota = 0;
game_state_t game_state = GAME_IDLE;



while(1)
{
    // 1) INPUT (preberi 1 znak)
    if (SCI_is_RX_buffer_not_empty())
    {
        SCI_RX_buffer_get_byte(&c);

        // START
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

            vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);

            printf("[PLAYER] Moja roka: %s%s | %s%s (vsota=%d)\r\n", karta_vrednost(roka[0].vrednost), karta_barva(roka[0].barva),
            														 karta_vrednost(roka[1].vrednost), karta_barva(roka[1].barva)
																	 ,vsota_roka_hit);
           // printf("[DEBUG] tick=%lu\r\n", HAL_GetTick());
            printf("[DEALER] %s%s [SKRITA]\r\n", karta_vrednost(dealer_roka[0].vrednost),karta_barva(dealer_roka[0].barva));

            game_state = GAME_PLAYER;

            if (stevilo_kart == 2 && vsota_roka_hit == 21)
            {
                printf("[BLACKJACK] PLAYER WINS\r\n");
                game_state = GAME_OVER;
            }
        }

        // HIT
        if (c == 'H' && game_state == GAME_PLAYER)
        {
            if (stevilo_kart < max_roka)
            {
                roka[stevilo_kart++] = CARD_draw();

                printf("[HIT] %s %s\r\n",
                       karta_vrednost(roka[stevilo_kart-1].vrednost),
                       karta_barva(roka[stevilo_kart-1].barva));
                vsota_roka_hit = 0;
                vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);
                printf("[PLAYER] vsota=%d\r\n", vsota_roka_hit);

                if (vsota_roka_hit > 21)
                {
                    printf("[BUST] PLAYER\r\n");
                    game_state = GAME_OVER;
                }
            }
            else
            {
                printf("[ERROR] max_roka\r\n");
            }
        }
        if(c == 'D' && game_state == GAME_PLAYER && stevilo_kart == 2) // DOUBLE --- lahko samo doublas (dvojna stava) pri dveh kartah in dobis samo eno

        	{
        		roka[stevilo_kart++] = CARD_draw();
        		vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);
        		printf("DOUBLE | karta %s | vsota%d\r\n",karta_vrednost(roka[stevilo_kart-1].vrednost),vsota_roka_hit);
        		if (vsota_roka_hit > 21)
        		{
        			printf("BUST");
        			game_state = GAME_OVER;
        		}
        		else
        		{
        			game_state = GAME_DEALER;
        			dealer_started = 0;
        		}
        	}

        // STAND -> prehod v dealer stanje
        if (c == 'S' && game_state == GAME_PLAYER)
        {
            printf("[STAND] PLAYER vsota=%d\r\n", vsota_roka_hit);
            game_state = GAME_DEALER;
            dealer_started = 0;   // da se dealer init izvede enkrat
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
    					}

    }

    // 2) DEALER (non-blocking: 1 poteza na loop)
    if (game_state == GAME_DEALER)
    {
        // init dealerja samo enkrat
        if (!dealer_started)
        {
            dealer_started = 1;
            dealer_vsota = vsota_roka_crnijaka(dealer_roka, dealer_kart);

            printf("[DEALER START] %s %s   (vsota=%d)\r\n",
                   //karta_vrednost(dealer_roka[0].vrednost), karta_barva(dealer_roka[0].barva),
                   karta_vrednost(dealer_roka[1].vrednost), karta_barva(dealer_roka[1].barva),
                   dealer_vsota);
        }

        // dealer vleče, dokler <17, ampak po 1 karto na iteracijo
        if (dealer_vsota < 17)
        {
            if (dealer_kart < max_roka)
            {
                dealer_roka[dealer_kart++] = CARD_draw();
                dealer_vsota = vsota_roka_crnijaka(dealer_roka, dealer_kart);

                printf("[DEALER HIT] %s %s  (vsota=%d)\r\n",
                       karta_vrednost(dealer_roka[dealer_kart-1].vrednost),
                       karta_barva(dealer_roka[dealer_kart-1].barva),
                       dealer_vsota);
            }
            else
            {
                printf("[DEALER] max_roka\r\n");
                game_state = GAME_OVER;
            }
        }
        else
        {
            // dealer konča
            printf("[DEALER STAND] vsota=%d\r\n", dealer_vsota);

            // rezultat
            if (dealer_vsota > 21)                      printf("[WIN] Dealer bust\r\n");
            else if (dealer_vsota > vsota_roka_hit)     printf("[LOSE] Dealer wins\r\n");
            else if (dealer_vsota < vsota_roka_hit)     printf("[WIN] Player wins\r\n");
            else                                        printf("[PUSH] Draw\r\n");

            game_state = GAME_OVER;
        }
    }
}
}

void DEMO_crnijaka_3(void) // dodal tipke in game state money ter banko in astave DEMO 3
{
uint8_t dealer_started = 0;
karta_t roka[max_roka];
uint8_t c;
uint8_t stevilo_kart = 0;
uint8_t vsota_roka_hit = 0;
karta_t dealer_roka[max_roka];
uint8_t dealer_kart = 0;
uint8_t dealer_vsota = 0;
game_state_t game_state = GAME_IDLE;
uint16_t banka = 990;
uint16_t stava = 10;



while(1)
{
		KBD_scan();

		buttons_enum_t key = KBD_get_pressed_button();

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

            vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);

            printf("[PLAYER] Moja roka: %s%s | %s%s (vsota=%d)\r\n", karta_vrednost(roka[0].vrednost), karta_barva(roka[0].barva),
            														 karta_vrednost(roka[1].vrednost), karta_barva(roka[1].barva)
																	 ,vsota_roka_hit);
           // printf("[DEBUG] tick=%lu\r\n", HAL_GetTick());
            printf("[DEALER] %s%s [SKRITA]\r\n", karta_vrednost(dealer_roka[0].vrednost),karta_barva(dealer_roka[0].barva));

            game_state = GAME_PLAYER;

            if (stevilo_kart == 2 && vsota_roka_hit == 21)
            {
                printf("[BLACKJACK] PLAYER WINS\r\n");

                game_state = GAME_OVER;
            }
        }

        // HIT
        if (c == 'H' && game_state == GAME_PLAYER)
        {
            if (stevilo_kart < max_roka)
            {
                roka[stevilo_kart++] = CARD_draw();

                printf("[HIT] %s %s\r\n",
                       karta_vrednost(roka[stevilo_kart-1].vrednost),
                       karta_barva(roka[stevilo_kart-1].barva));
                vsota_roka_hit = 0;
                vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);
                printf("[PLAYER] vsota=%d\r\n", vsota_roka_hit);

                if (vsota_roka_hit > 21)
                {
                    printf("[BUST] PLAYER\r\n");
                    game_state = GAME_OVER;
                }
            }
            else
            {
                printf("[ERROR] max_roka\r\n");
            }
        }
        if(c == 'D' && game_state == GAME_PLAYER && stevilo_kart == 2) // DOUBLE --- lahko samo doublas (dvojna stava) pri dveh kartah in dobis samo eno

        	{
        		roka[stevilo_kart++] = CARD_draw();
        		vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);
        		printf("DOUBLE | karta %s | vsota%d\r\n",karta_vrednost(roka[stevilo_kart-1].vrednost),vsota_roka_hit);
        		if (vsota_roka_hit > 21)
        		{
        			printf("BUST");
        			game_state = GAME_OVER;
        		}
        		else
        		{
        			game_state = GAME_DEALER;
        			dealer_started = 0;
        		}
        	}

        // STAND -> prehod v dealer stanje
        if (c == 'S' && game_state == GAME_PLAYER)
        {
            printf("[STAND] PLAYER vsota=%d\r\n", vsota_roka_hit);
            game_state = GAME_DEALER;
            dealer_started = 0;   // da se dealer init izvede enkrat
        }
        if(c == 'M' && game_state == GAME_IDLE )
            	{

            		printf("BANKA : %d STAVA : %d ", banka,stava);
            		game_state = GAME_MONEY;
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
    					}


    }
     if(game_state == GAME_MONEY)
     {
    	 if(c == 'D')
    	 {
    		 stava += 10;
    		 banka -= 10;
    		 printf("Stava = %d Banka =%d", stava,banka);
    	 }
    	 if(c == 'S')
    	 {
    		 stava -= 10;
    		 banka += 10;
    		 printf("Stava = %d Banka =%d", stava,banka);
    	 }
    	 if(c == 'C')
    	 {
    		 printf("Stava = %d OKEJ PRIPRAVLJENI", stava);
    		 game_state = GAME_IDLE;
    	 }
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
                   //karta_vrednost(dealer_roka[0].vrednost), karta_barva(dealer_roka[0].barva),
                   karta_vrednost(dealer_roka[1].vrednost), karta_barva(dealer_roka[1].barva),
                   dealer_vsota);
        }

        // dealer vleče, dokler <17, ampak po 1 karto na iteracijo
        if (dealer_vsota < 17)
        {
            if (dealer_kart < max_roka)
            {
                dealer_roka[dealer_kart++] = CARD_draw();
                dealer_vsota = vsota_roka_crnijaka(dealer_roka, dealer_kart);

                printf("[DEALER HIT] %s %s  (vsota=%d)\r\n",
                       karta_vrednost(dealer_roka[dealer_kart-1].vrednost),
                       karta_barva(dealer_roka[dealer_kart-1].barva),
                       dealer_vsota);
            }
            else
            {
                printf("[DEALER] max_roka\r\n");
                game_state = GAME_OVER;
            }
        }
        else
        {
            // dealer konča
            printf("[DEALER STAND] vsota=%d\r\n", dealer_vsota);

            // rezultat
            if (dealer_vsota > 21)                      printf("[WIN] Dealer bust\r\n");
            else if (dealer_vsota > vsota_roka_hit)     printf("[LOSE] Dealer wins\r\n");
            else if (dealer_vsota < vsota_roka_hit)     printf("[WIN] Player wins\r\n");
            else                                        printf("[PUSH] Draw\r\n");

            game_state = GAME_OVER;
        }
    }
}
}
void DEMO_crnijaka_4(void) //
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


uint16_t banka = 990;
uint16_t stava = 10;

uint8_t ui_dirty = 1; //spremenljivka dirty da risemo splash samo enkrat (brezveze vsakic, flikker) // stikalo za risanje ; 1 risi 0 ne risi
uint8_t ui_dirty_roke = 0;


uint8_t placana_runda = 0;

result_t rezultat = RES_NONE;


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
		//GFX_draw_gfx_object(&karta);

		napis_crnijaka();
		LEDs_write(0xFF);

		}
		if (key == BTN_ESC)
		{
			ui_state = UI_GAME;
			ui_dirty = 0;
			GFX_draw_gfx_object(&zacetni_ekran);
		}
		continue;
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
            placana_runda = 0;

          CARD_draw_gui(roka[0].barva, roka[0].vrednost, 100, 130);
          HAL_Delay(150);
          CARD_draw_gui(dealer_roka[0].barva, dealer_roka[0].vrednost, 100, 10);
          HAL_Delay(150);
          CARD_draw_gui(roka[1].barva, roka[1].vrednost, 135, 130);
          HAL_Delay(150);
          GFX_display_image_object(&karta_zadnja_stran_slika, 130, 10);
            //CARD_draw_gui(dealer_roka[stevilo_kart-1].barva, dealer_roka[stevilo_kart-1].vrednost, 135, 10);

            vsota_roka_hit = vsota_roka_crnijaka(roka, stevilo_kart);

            printf("[PLAYER] Moja roka: %s%s | %s%s (vsota=%d)\r\n", karta_vrednost(roka[0].vrednost), karta_barva(roka[0].barva),
            														 karta_vrednost(roka[1].vrednost), karta_barva(roka[1].barva)
																	 ,vsota_roka_hit);
           // printf("[DEBUG] tick=%lu\r\n", HAL_GetTick());
            printf("[DEALER] %s%s [SKRITA]\r\n", karta_vrednost(dealer_roka[0].vrednost),karta_barva(dealer_roka[0].barva));

            game_state = GAME_PLAYER;
            ui_dirty_roke = 1;


            if (stevilo_kart == 2 && vsota_roka_hit == 21)
            {
                printf("[BLACKJACK] PLAYER WINS\r\n");

                //napis_crnijaka();


                rezultat = GAME_result(vsota_roka_hit, dealer_vsota,stevilo_kart);
                payout_result(rezultat, &banka, stava);
                game_state = GAME_OVER;
                ui_dirty = 1;
                ui_dirty_roke = 1;

            }
        }

        // HIT
        	if (c == 'H' && game_state == GAME_PLAYER)
        	{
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
                		 	 	 	 	payout_result(rezultat, &banka, stava);
                		                game_state = GAME_OVER;
                		                ui_dirty = 1;
                		                ui_dirty_roke = 1;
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
    				placana_runda = 0;
    				ui_dirty = 1;
    				rezultat = RES_NONE;
    				stava = 10;
    			}
    	if(c == 'C' && game_state == GAME_OVER)
    	{
    		game_state = GAME_IDLE;
    		rezultat = RES_NONE;
    		ui_dirty_roke = 1;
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
                   //karta_vrednost(dealer_roka[0].vrednost), karta_barva(dealer_roka[0].barva),
                   karta_vrednost(dealer_roka[1].vrednost), karta_barva(dealer_roka[1].barva),
                   dealer_vsota);
        }


        // dealer vleče, dokler <17, ampak po 1 karto na iteracijo
        static uint32_t dealer_tmr = 0;

        if (HAL_GetTick() - dealer_tmr < 600) {
            // še ne, počakaj
        } else {
            dealer_tmr = HAL_GetTick();

            // tvoj obstoječ dealer hit/stand del ostane enak,
            // samo znotraj tega bloka

        if (dealer_vsota < 17)
        {
            if (dealer_kart < max_roka)
            {
                dealer_roka[dealer_kart++] = CARD_draw();
                ui_dirty_roke = 1;
                dealer_vsota = vsota_roka_crnijaka(dealer_roka, dealer_kart);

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


           printf("[DEALER STAND] vsota=%d\r\n", dealer_vsota);
            switch(rezultat)
            {
            case RES_IGRALEC_WIN:						printf("[WIN] Player wins\r\n"); 		break;
            case RES_IGRALEC_LOSE :         			printf("[LOSE] Dealer wins\r\n"); 		break;
            case RES_IGRALEC_BLACKJACK:  				printf("[BLACKJACK] Player wins\r\n");  break;
            case RES_PUSH: 							    printf("[PUSH] Draw\r\n"); 				break;
            default: break;


            }


           // ui_dirty = 1;
            ui_dirty_roke = 1;
        }
    }
}
    if (game_state == GAME_REVEAL)
    {
        // Tukaj so dealerjeve karte že razkrite na UI (ker ui_dirty_roke je sprožil redraw)
        // Zdaj šele izračunaj rezultat in izplačaj.

        if (!placana_runda)
        {
            rezultat = GAME_result(vsota_roka_hit, dealer_vsota, stevilo_kart);
            payout_result(rezultat, &banka, stava);
            placana_runda = 1;
        }

        // Zdaj lahko pokažeš rezultat
        game_state = GAME_OVER;
        ui_dirty_roke = 1;
    }

    if(game_state == GAME_OVER && !placana_runda)
    {
    	result_t res = GAME_result(vsota_roka_hit, dealer_vsota);
    	if(res == RES_IGRALEC_BLACKJACK)
    	{
    		banka += stava + (stava*3)/2;
    		printf("BLACKJACK banka = %d, stava = %d", banka,(3*stava)/2);
    	}
    	else if(res == RES_IGRALEC_WIN)
    	{
    		banka += (stava*2);
    		printf("win (banka = %d, stava = %d", banka,2*stava);
    	}
    	else if (res == RES_PUSH)
    	{
    		banka += stava;
    		printf("push (banka = %d, stava = %d", banka,stava);
    	}
    	else
    	{
    		printf("player lose (banka = %d, stava = %d", banka,stava);
    	}
    	placana_runda = 1;
    }

    RENDER:

    if(game_state == GAME_MONEY && ui_dirty)
    {

  		UI_draw_money_menu(banka, stava);

    	ui_dirty = 0;
    }
    else
    {
    	if(game_state == GAME_OVER && ui_dirty_roke)
    	    {
    	    	UI_rezultat(rezultat);
    	    	ui_dirty_roke = 0;
    	    }
    	    else if(ui_dirty_roke)

    {
        UI_draw_player_roka(roka, stevilo_kart);
        UI_draw_dealer_roka(game_state, dealer_roka, dealer_kart);
        UI_denar(banka,stava);
         ui_dirty_roke = 0;
    }

}


}
}
*/

