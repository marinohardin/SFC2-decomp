#include "unsorted/tSoundVolBar.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: a tMinMaxFloat global (0x00925078) that the destructor tells the same step as
// tGameSpeedBar's; its name and owner are not known.
extern tMinMaxFloat g_00925078;

// FUNCTION: STARFLEETOP 0x004c11c9
// FUNCTION: STARFLEETOP 0x004c11e5
tSoundVolBar::~tSoundVolBar()
{
	g_00925078.fn_00671520();
}
