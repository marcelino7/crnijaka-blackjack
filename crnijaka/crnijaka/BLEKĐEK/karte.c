/*
 * karte.c
 *
 *  Created on: Jan 9, 2026
 *      Author: marcel
 */
#include "karte.h"
#include "karte_slike.h"
#include <stdlib.h>
#include <stdio.h>
#include "stm32g4xx_hal.h"
#include "LCD.h"
#include "ugui.h"
#include "objekti.h"
#include "kbd.h"





void CARD_init(void)
{
	uint32_t seed = HAL_GetTick(); // srand klicemo samo enkrat --- teče od vklopa mcu
	srand(seed);
	//printf("seed: %lu \r\n", seed);
}
karta_t CARD_draw(void)
{
	karta_t c;
	c.vrednost =  ((rand()% 13) + 1); // random vrednost (+1 ker zacnemo z 1)
	c.barva = rand()% 4; // random barva
	return c;

};
const char* karta_vrednost(uint8_t vrednost)
{
	switch(vrednost)
	{
	case 1: return "A"; // AS
	case 2: return "2";
	case 3: return "3";
	case 4: return "4";
	case 5: return "5";
	case 6: return "6";
	case 7: return "7";
	case 8: return "8";
	case 9: return "9";
	case 10: return "10";
	case 11: return "J"; // JANEZ
	case 12: return "D"; // DAMA
	case 13: return "K"; // KRALJ
	default:
		return "?";
	}
}
const char* karta_barva(uint8_t barva) //simboli nedelajo hterm.exe
{
	switch(barva)
	{
	case 0:  return "KARA"; //♦
	case 3: return "SRC";//♥
	case 2: return "KRIZ";//♣
	case 1: return "PIK";//♠
	default: return "?";
	}
}
uint8_t karta_vrednost_crnijaka(karta_t karta) //pravilne vrednosti kart
{
	if(karta.vrednost >= 11 && karta.vrednost <= 13)
		return 10;
	else
		return karta.vrednost;
}

void karta_dve_roka(void) // dobimo dve karte (vrednost in barvo ter nakoncuse pravilno vsoto teh dvehkart)

{
	karta_t karta1 = CARD_draw();
	karta_t karta2 = CARD_draw();



	printf("Moja roka: \r\n");

	printf("Prva Karta: %s%s", karta_vrednost(karta1.vrednost), karta_barva(karta1.barva));
	printf("Druga Karta: %s%s", karta_vrednost(karta2.vrednost), karta_barva(karta2.barva));


	uint8_t roka_vrednost = karta_vrednost_crnijaka(karta1) + karta_vrednost_crnijaka(karta2);
	printf("Vsota kart: %d \r\n", roka_vrednost);
}

uint8_t karta_save_roka(karta_t *roka) // funkcija za shranitev roke da lahko potem hittamo

{
  roka[0] = CARD_draw();
  roka[1] = CARD_draw();

  uint8_t stevilo_kart = 2;

  //printf(" Moja Roka: \r\n");
  /*	  for(int i=0; i<stevilo_kart; i++)
  	  {
  		 // printf("%s %s", karta_vrednost(roka[i].vrednost),karta_barva(roka[i].barva));
  	  }
 uint8_t vsota_roka = 0;
	for(int i = 0; i <stevilo_kart; i++)
		{
		vsota_roka += karta_vrednost_crnijaka(roka[i]);
		}
	printf("Vsota kart: %d \r\n", vsota_roka); //vsota obeh kart
	*/return stevilo_kart;

}
uint8_t vsota_roka_crnijaka(karta_t *roka, uint8_t stevilo_kart)
{
	uint8_t stevilo_asov = 0;
	uint8_t vsota = 0;

	for(int i = 0; i < stevilo_kart; i++)
	{
		if(roka[i].vrednost == 1)//AS
		{
			vsota += 11; //vedno pristejemo vsoti 11
			stevilo_asov++; // sestejemo ase
		}
		else
		{
			vsota += karta_vrednost_crnijaka(roka[i]);
		}
	}
		while(vsota > 21 && stevilo_asov > 0) //če je vsota več kot 21 AS transformiramo v 1
		{
			vsota -= 10;
			stevilo_asov--;
		}
		return vsota;
}

static UG_COLOR CARD_barva_karte(uint8_t barva)
{
    // rdeči: karo(0) in srce(1)
    if (barva == 0 || barva == 3) return C_RED;
    else
    	{
    	return C_BLACK;
    	}
}



static void zafilana_kara(int16_t cx, int16_t cy, int16_t r, UG_COLOR col)
{
    UG_SetForecolor(col);
    // zgornja polovica
    for (int16_t dy = 0; dy <= r; dy++)
    {
        int16_t x1 = cx - dy;
        int16_t x2 = cx + dy;
        int16_t y  = cy - r + dy;

        UG_DrawLine(x1, y, x2, y, col);
    }

    // spodnja polovica
    for (int16_t dy = 0; dy <= r; dy++)
    {
        int16_t x1 = cx - (r - dy);
        int16_t x2 = cx + (r - dy);
        int16_t y  = cy + dy;

        UG_DrawLine(x1, y, x2, y, col);
    }
}
static void zafilan_trikotnik_spodnji_del(int16_t cx, int16_t cy, int16_t r, UG_COLOR col) //RISANJE SPODNJEGA DELA TRIKOTNIKA ZA KARO IN SRC


{
	UG_SetForecolor(col);

	   for (int16_t dy = 0; dy <= r; dy++)
	    {
	        int16_t x1 = cx - (r - dy);
	        int16_t x2 = cx + (r - dy);
	        int16_t y  = cy + dy;

	        UG_DrawLine(x1, y, x2, y, col);
	    }
}
static void zafilan_trikotnik_zgornji_del(int16_t cx, int16_t cy, int16_t r, UG_COLOR col)


{
	UG_SetForecolor(col);

	   for (int16_t dy = 0; dy <= r; dy++)
	    {
	        int16_t x1 = cx -  dy;
	        int16_t x2 = cx +  dy;
	        int16_t y  = cy + r + dy;

	        UG_DrawLine(x1, y, x2, y, col);
	    }
}
static void CARD_draw_suit_symbol(uint8_t barva, int16_t cx, int16_t cy, int16_t r, UG_COLOR col)
{
  UG_SetForecolor(col);

    switch (barva)
    {
        case 0: // KARO (diamond)
        	zafilana_kara(cx, cy, r, col);

            break;

        case 3: // SRCE (heart) - 2 kroga + trikotnik
            UG_FillCircle(cx - r/2, cy - r/3, r/2, col);
            UG_FillCircle(cx + r/2, cy - r/3, r/2, col);
            zafilan_trikotnik_spodnji_del(cx,cy,r,col);
            break;

        case 2: // KRIŽ (club) - 3 krogi + steblo
            UG_FillCircle(cx, cy - r/2, r/2, col);
            UG_FillCircle(cx - r/2, cy + r/6, r/2, col);
            UG_FillCircle(cx + r/2, cy + r/6, r/2, col);
            UG_DrawLine(cx, cy, cx, cy + r, col);
            UG_DrawLine(cx-1, cy, cx-1, cy + r, col);
            UG_DrawLine(cx+1, cy, cx+1, cy + r, col);
            break;

        case 1: // PIK (spade) - obrnjeno srce + steblo
        default:
        	   // krogca
        	    UG_FillCircle(cx - r/2, cy + r/6, r/2, col);
        	    UG_FillCircle(cx + r/2, cy + r/6, r/2, col);

        	    // vrh (∧)

        	    zafilan_trikotnik_zgornji_del(cx, cy-24, r, col);

        	    // steblo
        	    UG_DrawLine(cx, cy, cx, cy + r, col);
        	    UG_DrawLine(cx-1, cy, cx-1, cy + r, col);
        	    UG_DrawLine(cx+1, cy, cx+1, cy + r, col);
            break;
    }

}void CARD_draw_gui(uint8_t barva, uint8_t vrednost, int16_t x, int16_t y)

{
    const int16_t W = 60;
    const int16_t H = 90;
    int16_t x1 = x;
    int16_t y1 = y;
    int16_t x2 = x + W;
    int16_t y2 = y + H;
    UG_COLOR border = C_BLACK;
    UG_COLOR fill   = C_WHITE;
    UG_COLOR col    = CARD_barva_karte(barva);

    // 1) okvir + polnilo

    UG_FillRoundFrame(x1, y1, x2, y2,6, C_WHITE);
    UG_DrawRoundFrame(x1, y1,x2,y2,6,border);

    // 2) rank (zgoraj levo)
    UG_FontSelect(&FONT_12X20);
    UG_SetBackcolor(fill);
    UG_SetForecolor(col);
    UG_PutString(x + 4, y + 2, (char*)karta_vrednost(vrednost));

    // 3) simbol
    CARD_draw_suit_symbol(barva, x + W/2, y + H/2 + 5, 12, col);

    // 4) rank spodaj desno
    UG_S16 offset = (vrednost == 10) ? 12 : 0; //10 JE DALJSI OD OSTALIH ZATO PRI DESET OFFSET

    UG_PutString( x + W - 16 - offset, y + H - 22, karta_vrednost(vrednost)
    );

}
void TEST_cards(void) //SAMOTESTIRANJE
{

    UG_FillScreen(C_GREEN);

    CARD_draw_gui(0, 1, 10, 10);    // karo A
    CARD_draw_gui(1, 13, 80, 10);   // pik K
    CARD_draw_gui(2, 10, 150, 10);  // kriz 10
    CARD_draw_gui(3, 12, 220, 10);  // srce Q
    CARD_draw_gui(2, 4, 150, 120);  // kriz 10
    CARD_draw_gui(1, 6, 220, 120);  // srce Q
    CARD_draw_gui(0, 5, 10, 120);    // karo A
    CARD_draw_gui(1, 10, 80, 120);
   while(1){ KBD_scan(); }
}
void TEST_1(void)
{
	    OBJ_init();
	    UG_FillScreen(C_GREEN);
	    int16_t x1 = 10;
	    int16_t y1 = 10;
	    int16_t x2 = 100;
	    int16_t y2 = 100;
	    UG_FillFrame(x1, y1, x2, y2-10, C_WHITE);
	    UG_DrawFrame(x1, y1,x2,y2 ,C_BLACK);
	    while(1){ KBD_scan(); }
}
/*void CARD_tabela_init(void) // tabela za slike
{
	karte_slike_tabela[0][13]  = &karta_karo_as_slika;
	karte_slike_tabela[0][1]  = &karta_karo_2_slika;
	karte_slike_tabela[0][2]  = &karta_karo_3_slika;
	karte_slike_tabela[0][3]  = &karta_karo_4_slika;
	karte_slike_tabela[0][4]  = &karta_karo_5_slika;

	karte_slike_tabela[0][5]  = &karta_karo_6_slika;
	karte_slike_tabela[0][6]  = &karta_karo_7_slika;
	karte_slike_tabela[0][7]  = &karta_karo_8_slika;
	karte_slike_tabela[0][8]  = &karta_karo_9_slika;
	karte_slike_tabela[0][9]  = &karta_karo_10_slika;
	karte_slike_tabela[0][10] = &karta_karo_janez_slika;
	karte_slike_tabela[0][11] = &karta_karo_dama_slika;
	karte_slike_tabela[0][12] = &karta_karo_kralj_slika;

	karte_slike_tabela[1][0]  = &karta_pik_as_slika;
	karte_slike_tabela[1][1]  = &karta_pik_2_slika;
	karte_slike_tabela[1][2]  = &karta_pik_3_slika;
	karte_slike_tabela[1][3]  = &karta_pik_4_slika;
	karte_slike_tabela[1][4]  = &karta_pik_5_slika;
	karte_slike_tabela[1][5]  = &karta_pik_6_slika;
	karte_slike_tabela[1][6]  = &karta_pik_7_slika;
	karte_slike_tabela[1][7]  = &karta_pik_8_slika;
	karte_slike_tabela[1][8]  = &karta_pik_9_slika;
	karte_slike_tabela[1][9]  = &karta_pik_10_slika;
	karte_slike_tabela[1][10] = &karta_pik_janez_slika;
	karte_slike_tabela[1][11] = &karta_pik_dama_slika;
	karte_slike_tabela[1][12] = &karta_pik_kralj_slika;

	karte_slike_tabela[2][0]  = &karta_kriz_as_slika;
	karte_slike_tabela[2][1]  = &karta_kriz_2_slika;
	karte_slike_tabela[2][2]  = &karta_kriz_3_slika;
	karte_slike_tabela[2][3]  = &karta_kriz_4_slika;
	karte_slike_tabela[2][4]  = &karta_kriz_5_slika;
	karte_slike_tabela[2][5]  = &karta_kriz_6_slika;
	karte_slike_tabela[2][6]  = &karta_kriz_7_slika;
	karte_slike_tabela[2][7]  = &karta_kriz_8_slika;
	karte_slike_tabela[2][8]  = &karta_kriz_9_slika;
	karte_slike_tabela[2][9]  = &karta_kriz_10_slika;
	karte_slike_tabela[2][10] = &karta_kriz_janez_slika;
	karte_slike_tabela[2][11] = &karta_kriz_dama_slika;
	karte_slike_tabela[2][12] = &karta_kriz_kralj_slika;

	karte_slike_tabela[3][0]  = &karta_srce_as_slika;
	karte_slike_tabela[3][1]  = &karta_srce_2_slika;
	karte_slike_tabela[3][2]  = &karta_srce_3_slika;
	karte_slike_tabela[3][3]  = &karta_srce_4_slika;
	karte_slike_tabela[3][4]  = &karta_srce_5_slika;
	karte_slike_tabela[3][5]  = &karta_srce_6_slika;
	karte_slike_tabela[3][6]  = &karta_srce_7_slika;
	karte_slike_tabela[3][7]  = &karta_srce_8_slika;
	karte_slike_tabela[3][8]  = &karta_srce_9_slika;
	karte_slike_tabela[3][9]  = &karta_srce_10_slika;
	karte_slike_tabela[3][10] = &karta_srce_janez_slika;
	karte_slike_tabela[3][11] = &karta_srce_dama_slika;
	karte_slike_tabela[3][12] = &karta_srce_kralj_slika;
*/


