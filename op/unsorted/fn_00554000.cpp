// Unit:      unsorted/fn_00554000.cpp
// Functions: 0x00554004 to 0x00554223, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005541af_owner
{
public:
	int body_005541af(int a1);
	int fn_00554223(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

inline int fn_005541af_owner::body_005541af(int a1)
{
	return fn_00554223(m_8, 1, a1);
}

#include "unsorted/fn_005541af_vector.h"

// FUNCTION: STARFLEETOP 0x005541af
void fn_005541af_vector::fn_005541af( int arg )
{
	((fn_005541af_owner *)this)->body_005541af(arg);
}
