// Unit:      unsorted/fn_005FC6E1.cpp
// Functions: 0x005fc6e1 to 0x005fc7c3, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
extern tOptex g_00c39a10;
extern fn_0060810e_entry g_00879390;

// FUNCTION: STARFLEETOP 0x005fc781
fn_0060810e_entry* fn_005fc781()
{
	tOptex::tGuard guard( &g_00c39a10 );

	return &g_00879390;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_00879398;

// FUNCTION: STARFLEETOP 0x005fc79c
int fn_005fc79c()
{
	tOptex::tGuard guard( &g_00c39a10 );

	return g_00879398;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005fc7bc_owner
{
public:
	int fn_005fc7bc();

	char	pad00[0xf8];
	int	m_f8;
};

// FUNCTION: STARFLEETOP 0x005fc7bc
int fn_005fc7bc_owner::fn_005fc7bc()
{
	return m_f8;
}
