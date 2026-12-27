#include "unsorted/tSoundVolBar.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tIndividualShipSystem.h"	// g_0084b47c

// HYPOTHESIS: a tMinMaxFloat global (0x00925078) that the destructor tells the same step as
// tGameSpeedBar's; its name and owner are not known.
extern tMinMaxFloat g_00925078;

// FUNCTION: STARFLEETOP 0x004c1155
tSoundVolBar::tSoundVolBar()
{
	g_00925078.vfunction6( 0.0f, 100.0f );
	g_00925078.vfunction3( (float)g_0084b47c->vfunction18() );
}

// FUNCTION: STARFLEETOP 0x004c11c9
// FUNCTION: STARFLEETOP 0x004c11e5
tSoundVolBar::~tSoundVolBar()
{
	g_00925078.fn_00671520();
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c159c ??_EtSoundVolBar@@WOE@AEPAXI@Z
