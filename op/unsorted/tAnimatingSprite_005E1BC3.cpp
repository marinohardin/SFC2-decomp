// Unit:      unsorted/tAnimatingSprite_005E1BC3.cpp
// Functions: 0x005e1bc3 to 0x005e1bc3, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAnimatingSprite.h"

// HYPOTHESIS: tAnimatingSprite's default constructor, by the vftable 0x007b4fa8 it stores.
// FUNCTION: STARFLEETOP 0x005e1bc3
tAnimatingSprite::tAnimatingSprite() :
	field_28( 0 ),
	field_2c( 0 ),
	field_30( new tWinClock ),
	field_34( 0x43 )
{
}
