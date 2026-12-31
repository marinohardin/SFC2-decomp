//	tButton.cpp
#include "unsorted/tValueBtn.h"

// FUNCTION: STARFLEETOP 0x004c1806
tButton::tButton()
{
	field_10c = 0;
}

// The destructor is inline, as unsorted/t2DMapControl.cpp also expands it; the vftable the
// constructor stores makes this unit emit the copy claimed here.
// The deleting destructor (0x004c1885) is emitted with the same vftable.
// FUNCTION: STARFLEETOP 0x004c1885
// FUNCTION: STARFLEETOP 0x004c1847
inline tButton::~tButton()
{
}
