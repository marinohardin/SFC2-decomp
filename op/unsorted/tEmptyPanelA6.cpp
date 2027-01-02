// Unit:      unsorted/tEmptyPanelA6.cpp
// Functions: 0x0048fec2 to 0x0048fec2, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

// The panel's name: a pointer to a string.
extern const char *g_0084d1c4;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 11).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tEmptyPanelA6.h"





// FUNCTION: STARFLEETOP 0x0048fec2
tEmptyPanelA6::tEmptyPanelA6()
{
	field_08 = g_0084d1c4;
	field_04 = 0;
	g_00917cdc->vfunction11( 0 );
	vfunction4();
	static tObject_0040ce21 marker( "A6 empty" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0048ff3b _$E3
