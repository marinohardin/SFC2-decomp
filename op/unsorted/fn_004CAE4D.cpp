#include "unsorted/c_0046aa10_msg.h"

// Unit:      unsorted/fn_004CAE4D.cpp
// Functions: 0x004cae4d to 0x004cae4d, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: cdecl, two arguments; the first is not read, the second is the message id.
// FUNCTION: STARFLEETOP 0x004cae4d
int fn_004cae4d( int param_1, int param_2 )
{
	c_0046aa10_message msg;
	msg.id = param_2;
	fn_0046aa2b( &msg );
	return 0;
}
