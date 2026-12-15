#include "unsorted/tScrollSpeedBar.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: a tMinMaxFloat global that the destructor tells the same step as tSoundVolBar's;
// 0x00925028 is inferred from the 0x28 spacing of its siblings (0x009250a0, 0x00925078,
// 0x00925050) and is not verified; its name and owner are not known.
extern tMinMaxFloat g_00925028;

// FUNCTION: STARFLEETOP 0x004c14e1
// FUNCTION: STARFLEETOP 0x004c14fd
tScrollSpeedBar::~tScrollSpeedBar()
{
	g_00925028.fn_00671520();
}
