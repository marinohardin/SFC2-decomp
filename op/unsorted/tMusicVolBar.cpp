#include "unsorted/tMusicVolBar.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: a tMinMaxFloat global (0x00925050) that the destructor tells the same step as
// tSoundVolBar's (0x00925078); its name and owner are not known.
extern tMinMaxFloat g_00925050;

// FUNCTION: STARFLEETOP 0x004c12d5
// FUNCTION: STARFLEETOP 0x004c12f1
tMusicVolBar::~tMusicVolBar()
{
	g_00925050.fn_00671520();
}
