/*
 * periodic_services.c
 *
 *  Created on: May 19, 2025
 *      Author: Marcel
 */


#include "periodic_services.h"		// lastne definicije modula
#include "kbd.h"
#include "LED.h"




typedef struct
{
	TIM_TypeDef * timer;

} periodic_services_handle_t;


periodic_services_handle_t periodic_services;



void PSERV_init(void) {
	periodic_services.timer = TIM6;
	LL_TIM_EnableCounter(periodic_services.timer);
}

void PSERV_enable(void) {
	LL_TIM_EnableIT_UPDATE(periodic_services.timer);
}

void PSERV_disable(void) {
	LL_TIM_DisableIT_UPDATE(periodic_services.timer);
}

void PSERV_run_services_Callback(void) {
	KBD_scan();
	KBD_demo();
}





