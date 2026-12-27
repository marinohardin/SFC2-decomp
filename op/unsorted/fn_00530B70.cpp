// Unit:      unsorted/fn_00530B70.cpp
// Functions: 0x00530b70 to 0x00530c03, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/C_00530b76.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00530b70_owner
{
public:
	int fn_00530b70();
};

// FUNCTION: STARFLEETOP 0x00530b70
int fn_00530b70_owner::fn_00530b70()
{
	return 0x80;
}

// FUNCTION: STARFLEETOP 0x00530b76
C_00530b76::C_00530b76() : m_000(0)
{
	for (int i = 0; i < 62; i++)
	{
		m_004[i] = 0;
		m_0fc[i] = "";
	}
}

// FUNCTION: STARFLEETOP 0x00530bed
C_00530b76::~C_00530b76()
{
	// The strings are destroyed by the compiler's member destruction.
}
