// Unit:      unsorted/fn_00614000.cpp
// Functions: 0x006140e0 to 0x00614120, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00613f80_Target.h"

// FUNCTION: STARFLEETOP 0x006140e0
fn_00613f80_Target::~fn_00613f80_Target()
{
	if ( m50 )
	{
		if ( m30 )
		{
			delete m30;
			m30 = 0;
		}
		if ( m34 )
		{
			delete m34;
			m34 = 0;
		}
		m50 = false;
	}
}
