// Unit:      unsorted/tQuickChargeBtn.cpp
// Functions: 0x004c8ef3 to 0x004c8ef3, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tQuickChargeBtn.h"

extern unsigned char g_009254f4;	// HYPOTHESIS: a flag, as in unsorted/fn_004C8F07.cpp
void fn_004c8f07( unsigned char value );

// FUNCTION: STARFLEETOP 0x004c8ef3
void tQuickChargeBtn::vfunction43( tPoint pt )
{
	fn_004c8f07( g_009254f4 == 0 );
}
