// Unit:      unsorted/fn_005159BE.cpp
// Functions: 0x005159be to 0x005159be, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// The class is in unsorted/fn_005159be_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005159be_owner.h"

















// FUNCTION: STARFLEETOP 0x005159be
short fn_005159be_owner::fn_005159be() const
{
	signed char index = m_25 - 1;
	if( index < 0 )
		return 0;
	return m_28[index].m_00;
}
