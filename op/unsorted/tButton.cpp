//	tButton.cpp
#include "unsorted/tValueBtn.h"

// FUNCTION: STARFLEETOP 0x004c1806
tButton::tButton()
{
	field_10c = 0;
}

// The destructor is inline, as unsorted/t2DMapControl.cpp also expands it; the vftable the
// constructor stores makes this unit emit the copy claimed here.
// FUNCTION: STARFLEETOP 0x004c1847
inline tButton::~tButton()
{
}
