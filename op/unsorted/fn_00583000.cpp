// Unit:      unsorted/fn_00583000.cpp
// Functions: 0x00583110 to 0x005838b1, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00583281_owner
{
public:
	int fn_00583281(int a1);
	int fn_005835f2(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00583281
int fn_00583281_owner::fn_00583281(int a1)
{
	return fn_005835f2(m_8, 1, a1);
}

#include <new>

#include "unsorted/tMissionProfile.h"

// HYPOTHESIS: the class whose copy constructor is 0x00529d55; only that member is needed here.
class fn_00529d55_elem
{
public:
	fn_00529d55_elem(const fn_00529d55_elem& other);
};

// HYPOTHESIS: the library allocator's construct() instantiation for the class above.
// FUNCTION: STARFLEETOP 0x00583884
void fn_00583884(fn_00529d55_elem* _P, const fn_00529d55_elem& _V)
{
	new ((void*)_P) fn_00529d55_elem(_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for tMissionInfo.
// FUNCTION: STARFLEETOP 0x005838b1
void fn_005838b1(tMissionProfile::tMissionInfo* _P, const tMissionProfile::tMissionInfo& _V)
{
	new ((void*)_P) tMissionProfile::tMissionInfo(_V);
}
