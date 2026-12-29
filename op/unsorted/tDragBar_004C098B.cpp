// Unit:      unsorted/tDragBar_004C098B.cpp
// Functions: 0x004c098b to 0x004c0a12, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDragBar.h"

// FUNCTION: STARFLEETOP 0x004c098b
void tDragBar::vfunction53()
{
	vfunction48();
}

// FUNCTION: STARFLEETOP 0x004c0993
void tDragBar::vfunction37( tAsset *asset )
{
	fn_004bfde4( asset, 0 );
}

// FUNCTION: STARFLEETOP 0x004c09a1
int tDragBar::vfunction20()
{
	return field_114;
}

// The body is empty in the original: all of 0x004c09c8 is the compiler's own work (the two
// vftables, then ~tVisNotifiee at 0x00684940 and ~tControl).
// FUNCTION: STARFLEETOP 0x004c09ac
// FUNCTION: STARFLEETOP 0x004c09c8
tDragBar::~tDragBar()
{
}

#include "unsorted/tAmbientLightBar.h"

// FUNCTION: STARFLEETOP 0x004c0a12
tAmbientLightBar *fn_004c0a12()
{
	return new tAmbientLightBar;
}

// The adjustor thunk of tDragBar's deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c1591 ??_EtDragBar@@WOE@AEPAXI@Z
