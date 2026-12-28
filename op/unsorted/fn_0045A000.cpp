// Unit:      unsorted/fn_0045A000.cpp
// Functions: 0x0045a0f1 to 0x0045a37b, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kSelectMap.h"

int fn_0043244f();

#include "unsorted/fn_0045a0f1_owner.h"














// FUNCTION: STARFLEETOP 0x0045a0f1
void fn_0045a0f1_owner::fn_0045a0f1()
{
	// MATCH-ONLY: the original loads gNetControl into ecx for the call, as for a member of
	// tNetControl that never reads this; the callee is claimed as a free function.
	if ( m_c >= ((int (__fastcall *)(tNetControl *))fn_0043244f)( &gNetControl ) && m_0 )
	{
		m_8 = 1;
		m_12 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x0045a37b
tNetMsg_kSelectMap::tNetMsg_kSelectMap()
{
}
