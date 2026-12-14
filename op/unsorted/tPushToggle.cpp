//	tPushToggle.cpp: tPushToggle (original file unknown).

#include "unsorted/tControl.h"
#include "unsorted/tPushToggle.h"

// FUNCTION: STARFLEETOP 0x004c8f92
void tPushToggle::fn_004c8f92()
{
	// MATCH-ONLY: the cast; RTTI makes tButton a tControl, but tValueBtn.h declares it on
	// tVisObject, so the state flags and slot 41 (vfunction42) are reached through tControl.
	tControl *control = (tControl *)(tVisObject *)this;
	control->field_68 |= 4;
	control->vfunction42();
}
