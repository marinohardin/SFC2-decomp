// Unit:      unsorted/tVoiceVolBar.cpp
// Functions: 0x004c136d to 0x004c13fd, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tVoiceVolBar.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tIndividualShipSystem.h"	// g_0084b47c

// The step value 0x004c06c3 initializes (unsorted/fn_004C0409.cpp).
#include "unsorted/g_00925028_Owner.h"

// FUNCTION: STARFLEETOP 0x004c136d
tVoiceVolBar::tVoiceVolBar()
{
	g_00925028_Owner::g_00925028.vfunction6( 0.0f, 100.0f );
	g_00925028_Owner::g_00925028.vfunction3( (float)g_0084b47c->vfunction20() );
}

// FUNCTION: STARFLEETOP 0x004c13e1
// FUNCTION: STARFLEETOP 0x004c13fd
tVoiceVolBar::~tVoiceVolBar()
{
	g_00925028_Owner::g_00925028.fn_00671520();
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c15c8 ??_EtVoiceVolBar@@WOE@AEPAXI@Z
