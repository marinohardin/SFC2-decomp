// Unit:      unsorted/fn_004CAF1B.cpp
// Functions: 0x004caf1b to 0x004caf40, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/fn_004bf6b9_owner.h"

int fn_0046abb3();

// HYPOTHESIS: a byte that gates the call; its meaning is not known.
extern unsigned char g_0092553c;

// FUNCTION: STARFLEETOP 0x004caf1b
void fn_004bf6b9_owner::fn_004caf1b( fn_004d3ef7_object* arg1 )
{
	if( g_0092553c >= 1 )
	{
		int value = fn_0046abb3();
		if( value )
			fn_004caf40( arg1, value );
	}
}
