// Unit:      unsorted/fn_0045A000.cpp
// Functions: 0x0045a0f1 to 0x0045a37b, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kSelectMap.h"

int fn_0043244f();

// HYPOTHESIS: the class is not known; a flag, a byte it sets, a limit and a second byte it sets.
class fn_0045a0f1_owner
{
public:
	void fn_0045a0f1();

	char	m_0;
	char	pad01[0x7];
	char	m_8;
	char	pad09[0x3];
	int		m_c;
	char	pad10[0x2];
	char	m_12;
};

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
