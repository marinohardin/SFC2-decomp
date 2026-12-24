// Unit:      unsorted/fn_005F1000.cpp
// Functions: 0x005f105c to 0x005f1260, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the words at +0x104 and +0x108.
class fn_005f105c_owner
{
public:
	long fn_005f105c();
	long fn_005f107f();

	char	pad00[0x104];
	long	m_104;
	long	m_108;
	char	pad10c[0x118 - 0x10c];
	tOptex	m_118;
};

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

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the bytes at +0xc.
class fn_005f10f4_owner
{
public:
	unsigned char* fn_005f10f4();

	char			pad00[0xc];
	unsigned char	m_0c[0x118 - 0xc];
	tOptex			m_118;
};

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
