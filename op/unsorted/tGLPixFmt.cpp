// Unit:      unsorted/tGLPixFmt.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define TUNIFONT_DTOR_OUT_OF_LINE    // MATCH-ONLY: see Tiger/tUniFont.h
#include "unsorted/tState_Tactical.h"
#include "unsorted/fn_00919f00_object.h"

// The destructor of the static object at 0x00919f00; the sprite's destructor is inlined.
// FUNCTION: STARFLEETOP 0x004b6463
fn_00919f00_object::~fn_00919f00_object()
{
	fn_004b6642();
}
