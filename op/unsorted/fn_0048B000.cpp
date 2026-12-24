// Unit:      unsorted/fn_0048B000.cpp
// Functions: 0x0048ba83 to 0x0048bc40, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the owner is unknown: two arrays of six value objects, at 0x0 and 0xa8.
class fn_0048bb67_object
{
public:
	void fn_0048bb67( int selected, long value );

	tValue<long> field_0x0[6];
	tValue<long> field_0xa8[6];
};

// FUNCTION: STARFLEETOP 0x0048bb67
void fn_0048bb67_object::fn_0048bb67( int selected, long value )
{
	for ( int i = 0; i < 6; i++ )
	{
		field_0x0[i] = value;
		field_0xa8[i] = i == selected;
	}
}
