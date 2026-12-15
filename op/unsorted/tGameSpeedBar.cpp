//	tGameSpeedBar.cpp: members of tGameSpeedBar.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tGameSpeedBar.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35ac
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: the tMinMaxFloat global at 0x009250a0 that the destructor also releases.
extern tMinMaxFloat g_009250a0;
// HYPOTHESIS: an int global, read as the game speed setting (tGameState shows it as a count).
extern int g_0090bf08;

// FUNCTION: STARFLEETOP 0x004c025f
void tGameSpeedBar::vfunction49()
{
	// The speed is a whole number, at least 1.
	field_114 = (long)( field_114 + 0.5 );
	if ( field_114 < 1.0f )
		field_114 = 1.0f;
	tDragBar::vfunction49();
	tValue< long > *speed = &field_124;
	speed->vfunction2( (long)field_114 );
}

// FUNCTION: STARFLEETOP 0x004c02c1
void tGameSpeedBar::vfunction37( tAsset *asset )
{
	fn_004bfde4( asset, 0 );
	field_11c = 11.0f;
	field_118 = 1.0f;
	g_009250a0.vfunction3( (float)g_0090bf08 );
	static tObject_0040ce21 marker( "Rush Hour" );
	tValue< long > *speed = &field_124;
	fn_004d35ac( speed, "GameSpeed" );
	vfunction55( g_009250a0 );
	speed->vfunction2( (long)(float)g_009250a0 );
}
