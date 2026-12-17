#include "unsorted/tScrollSpeedBar.h"
#include "unsorted/tValueBase.h"

// A tMinMaxFloat global that the destructor tells the same step as tSoundVolBar's: the
// original loads 0x00925000 (mov ecx, 0x925000 at 0x004c1522), which 0x004c0729 initializes
// just before this class's code; its name and owner are not known.
extern tMinMaxFloat g_00925000;

// FUNCTION: STARFLEETOP 0x004c14e1
// FUNCTION: STARFLEETOP 0x004c14fd
tScrollSpeedBar::~tScrollSpeedBar()
{
	g_00925000.fn_00671520();
}
