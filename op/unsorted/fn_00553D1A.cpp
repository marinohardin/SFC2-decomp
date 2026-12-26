// Unit:      unsorted/fn_00553D1A.cpp
// Functions: 0x00553d1a to 0x00553d1a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00553d1a_owner.h"
// The classes are in the header above; empty lines keep the line numbers.
















// FUNCTION: STARFLEETOP 0x00553d1a
fn_00553d1a_elem* fn_00553d1a_owner::fn_00553d1a()
{
	if( m_10.size() == 0 )
	{
		return 0;
	}
	return m_10.begin();
}
