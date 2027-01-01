#include "unsorted/tScrollSpeedBar.h"
#include "unsorted/tValueBase.h"

// A tMinMaxFloat global that the destructor tells the same step as tSoundVolBar's: the
// original loads 0x00925000 (mov ecx, 0x925000 at 0x004c1522), which 0x004c0729 initializes
// just before this class's code; its name and owner are not known.
#include "unsorted/g_00925000_Owner.h"

// The scroll speed (0x0050b2ad sets it).
extern float g_008586d4;

// FUNCTION: STARFLEETOP 0x004c1479
tScrollSpeedBar::tScrollSpeedBar()
{
	g_00925000_Owner::g_00925000.vfunction6( 0.0f, 50.0f );
	g_00925000_Owner::g_00925000.vfunction3( g_008586d4 );
}

// FUNCTION: STARFLEETOP 0x004c14e1
// FUNCTION: STARFLEETOP 0x004c14fd
tScrollSpeedBar::~tScrollSpeedBar()
{
	g_00925000_Owner::g_00925000.fn_00671520();
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c1565 ??_EtScrollSpeedBar@@WOE@AEPAXI@Z
