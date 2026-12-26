// Unit:      unsorted/fn_005F1000.cpp
// Functions: 0x005f105c to 0x005f1260, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// The class is in unsorted/fn_005f105c_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005f105c_owner.h"












// FUNCTION: STARFLEETOP 0x005f105c
long fn_005f105c_owner::fn_005f105c()
{
	m_118.Enter();
	long result = m_104;
	m_118.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005f107f
long fn_005f105c_owner::fn_005f107f()
{
	m_118.Enter();
	long result = m_108;
	m_118.Leave();
	return result;
}

// The class is in unsorted/fn_005f10f4_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005f10f4_owner.h"









// FUNCTION: STARFLEETOP 0x005f10f4
unsigned char* fn_005f10f4_owner::fn_005f10f4()
{
	m_118.Enter();
	unsigned char* result = m_0c;
	m_118.Leave();
	// MATCH-ONLY: two returns, as for 0x005ee30a.
	if( result )
		return result;
	return result;
}

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the double at +0x110.
class fn_005f1114_owner
{
public:
	void fn_005f1114( double value );

	char	pad00[0x110];
	double	m_110;
	tOptex	m_118;
};

// FUNCTION: STARFLEETOP 0x005f1114
void fn_005f1114_owner::fn_005f1114( double value )
{
	m_118.Enter();
	m_110 = value;
	m_118.Leave();
}
