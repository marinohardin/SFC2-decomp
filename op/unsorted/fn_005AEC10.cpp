// Unit:      unsorted/fn_005AEC10.cpp
// Functions: 0x005aec10 to 0x005aedc3, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/fn_0042b0fd_owner.h"

// HYPOTHESIS: a number, a second word and the IDs gathered for the entry; its class is not known.
struct fn_005aec10_element
{
	int field_00;
	int field_04;
	fn_0042b0fd_owner field_08;
};

// Numbers the elements from zero and empties each one.
// HYPOTHESIS: a free function; its caller and its name are not known.
// FUNCTION: STARFLEETOP 0x005aec10
void __stdcall fn_005aec10( std::vector< fn_005aec10_element >& elements )
{
	int index = 0;
	for( std::vector< fn_005aec10_element >::iterator i = elements.begin(); i != elements.end(); ++i )
	{
		i->field_00 = index;
		i->field_04 = 0;
		i->field_08.clear();
		++index;
	}
}
