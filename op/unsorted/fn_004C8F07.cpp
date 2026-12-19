// Unit:      unsorted/fn_004C8F07.cpp
// Functions: 0x004c8f07 to 0x004c8f19, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPushToggle.h"

extern unsigned char g_009254f4;	// HYPOTHESIS: a flag; its type and owner are not known

// FUNCTION: STARFLEETOP 0x004c8f07
void fn_004c8f07( unsigned char value )
{
	if( value != g_009254f4 )
	{
		g_009254f4 = value;
	}
}

// HYPOTHESIS: the factory of tPushToggle (0x004c8f4e is its constructor; the object is 0x184 bytes).
// FUNCTION: STARFLEETOP 0x004c8f19
tPushToggle* fn_004c8f19()
{
	return new tPushToggle;
}
