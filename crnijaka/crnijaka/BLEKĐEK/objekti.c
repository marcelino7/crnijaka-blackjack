


// ----------- Include other modules (for private) -------------


// ------ Standard C libraries -----

#include <string.h>		// support for memory copy





// -------- System level modules -------



#include "kbd.h"				// for demo only
//#include "timing_utils.h"		// for demo only



// -------- Application level modules -------

#include "objekti.h"

#include "karte_slike.h"




// ---------------------- Private definitions ------------------



// ---- Object for defining application settings and status ------



game_status_t	game_status;

canvas_t		canvas;



// --- Graphical objects ----

graphic_object_t	splash_screen;
graphic_object_t	background;
graphic_object_t	zacetni_ekran;
graphic_object_t	press_any_key_sprite;
graphic_object_t	karta_zadnja_stran;





// ------- Compound objects -------








// ------------- Public function implementations --------------

// init all the objects
void OBJ_init(void)
{
	// init settings

	OBJ_init_game_status();
	OBJ_init_canvas();

	// full screen images
	OBJ_init_splash_screen();
	OBJ_init_background();
	//OBJ_init_karta();
	// sprites
	//OBJ_init_game_over_sprite();
	OBJ_init_press_any_key_sprite();

	// text boxes



}







void OBJ_init_game_status(void)
{
	game_status.score = 0;
}






// object "constructor"
void OBJ_init_canvas(void)
{
	// whole area
		canvas.whole_area.x_min = 0;
		canvas.whole_area.y_min = 0;

		canvas.whole_area.x_max = DISPLAY_SIZE_X - 1;
		canvas.whole_area.y_max = DISPLAY_SIZE_Y - 1;

		canvas.whole_area.x_center = DISPLAY_CENTER_X;
		canvas.whole_area.y_center = DISPLAY_CENTER_Y;



	// above ground area
		canvas.above_ground.x_min = 0;
		canvas.above_ground.y_min = 0;

		canvas.above_ground.x_max = canvas.whole_area.x_max;
		canvas.above_ground.y_max = 200;

		canvas.above_ground.x_center = DISPLAY_CENTER_X;
		canvas.above_ground.y_center = canvas.above_ground.y_max/2;


	// below ground area
		canvas.below_ground.x_min = 0;
		canvas.below_ground.y_min = canvas.above_ground.y_max + 1;

		canvas.below_ground.x_max = canvas.whole_area.x_max;
		canvas.below_ground.y_max = canvas.whole_area.y_max;

		canvas.below_ground.x_center = DISPLAY_CENTER_X;
		canvas.below_ground.y_center = (canvas.below_ground.y_max - canvas.below_ground.y_min) / 2;
}









// ------------------ FULL SCREEN IMAGES ----------------------


// object "constructor"
void OBJ_init_splash_screen(void) //MOJ TA PRVI
{
	// init graphic object

		// init image
		splash_screen.image.image_array = (uint16_t*) splash_screen_img;

		splash_screen.image.size_x = 320;
		splash_screen.image.size_y = 240;
		splash_screen.image.size = splash_screen.image.size_x * splash_screen.image.size_y;

		// init the graphic object location
		GFX_init_location_restrictions (&splash_screen, &canvas.whole_area );
		GFX_init_gfx_object_location( &splash_screen, 0, 0);


		// set the initial object velocity
		GFX_set_gfx_object_velocity(&splash_screen, 0, 0);

		// set edge parameters
		splash_screen.edge_behavior = EDGE_IGNORE;



}



// object "constructor"
void OBJ_init_background(void) //ZACETNIEKRAN
{
	// init graphic object

		// init image
		zacetni_ekran.image.image_array = (uint16_t*) zacetni_ekran_slika;

		zacetni_ekran.image.size_x = 320;
		zacetni_ekran.image.size_y = 240;
		zacetni_ekran.image.size = zacetni_ekran.image.size_x * zacetni_ekran.image.size_y;

		// init the graphic object location
		GFX_init_location_restrictions (&zacetni_ekran, &canvas.whole_area );
		GFX_init_gfx_object_location( &zacetni_ekran, 0, 0);


		// set the initial object velocity
		GFX_set_gfx_object_velocity(&zacetni_ekran, 0, 0);

		// set edge parameters
		zacetni_ekran.edge_behavior = EDGE_IGNORE;


}


// ------------------ SPRITES ----------------------




// object "constructor"
void OBJ_init_press_any_key_sprite(void) //TA PRVI SCREEN SPRITE PRESS ANY KEY
{
	// init graphic object

		// init image
		press_any_key_sprite.image.image_array = (uint16_t*) press_any_key_img;

		press_any_key_sprite.image.size_x = 260;
		press_any_key_sprite.image.size_y = 23;
		press_any_key_sprite.image.size = press_any_key_sprite.image.size_x * press_any_key_sprite.image.size_y;

		// init the graphic object location
		GFX_init_location_restrictions (&press_any_key_sprite, &canvas.whole_area );
		GFX_init_gfx_object_location( &press_any_key_sprite, 30, 150);


		// set the initial object velocity
		GFX_set_gfx_object_velocity(&press_any_key_sprite, 0, 0);


		// set edge parameters
		press_any_key_sprite.edge_behavior = EDGE_IGNORE;

}
