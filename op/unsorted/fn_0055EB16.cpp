// Unit:      unsorted/fn_0055EB16.cpp
// Functions: 0x0055eb16 to 0x0055eec6, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "unsorted/tNotify.h"

// HYPOTHESIS: the library's _Construct for a tNotify element.
// FUNCTION: STARFLEETOP 0x0055ece2
void fn_0055ece2(tNotify* _P, const tNotify& _V)
{
	new ((void*)_P) tNotify(_V);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055ee52_owner
{
public:
	int fn_0055ee52(int a1);
	int fn_0055eec6(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0055ee52
int fn_0055ee52_owner::fn_0055ee52(int a1)
{
	return fn_0055eec6(m_8, 1, a1);
}
