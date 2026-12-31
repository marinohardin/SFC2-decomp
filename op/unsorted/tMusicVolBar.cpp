#include "unsorted/tMusicVolBar.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tIndividualShipSystem.h"	// g_0084b47c

// HYPOTHESIS: a tMinMaxFloat global (0x00925050) that the destructor tells the same step as
// tSoundVolBar's (0x00925078); its name and owner are not known.
#include "unsorted/g_00925050_Owner.h"

// FUNCTION: STARFLEETOP 0x004c1261
tMusicVolBar::tMusicVolBar()
{
	g_00925050_Owner::g_00925050.vfunction6( 0.0f, 100.0f );
	g_00925050_Owner::g_00925050.vfunction3( (float)g_0084b47c->vfunction25() );
}

// FUNCTION: STARFLEETOP 0x004c12d5
// FUNCTION: STARFLEETOP 0x004c12f1
tMusicVolBar::~tMusicVolBar()
{
	g_00925050_Owner::g_00925050.fn_00671520();
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c15b2 ??_EtMusicVolBar@@WOE@AEPAXI@Z
