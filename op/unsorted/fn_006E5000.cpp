// Unit:      unsorted/fn_006E5000.cpp
// Functions: 0x006e5190 to 0x006e5e90, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006e0520_owner.h"

// HYPOTHESIS: a reference-counted owner with two further fields that pick the state it ends in;
// the class is not known.
class fn_006e5310_object : public fn_006e0520_owner
{
public:
	void fn_006e5310();

	char pad3c[0x58];
	int m94;
	int m98;
};

// FUNCTION: STARFLEETOP 0x006e5310
void fn_006e5310_object::fn_006e5310()
{
	if ( m94 )
		fn_006e0530( 0x186ef );
	else if ( m98 )
		fn_006e0530( 0x186f0 );
	else
		fn_006e0530( 0 );
}
