// Unit:      unsorted/fn_005B6902.cpp
// Functions: 0x005b6902 to 0x005b6902, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: an ordering on the float at +0x14.
#include "unsorted/fn_005b6902_owner.h"








// FUNCTION: STARFLEETOP 0x005b6902
bool fn_005b6902_owner::fn_005b6902( const fn_005b6902_owner &other ) const
{
	return m_14 < other.m_14 ? true : false;
}
