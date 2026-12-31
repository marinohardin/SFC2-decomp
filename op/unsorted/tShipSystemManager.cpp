// Unit:      unsorted/tShipSystemManager.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tShipSystemManager.h"

// HYPOTHESIS: a global tMatrix at 0x0090b310; its name is not known.
// FUNCTION: STARFLEETOP 0x00442bcd
// FUNCTION: STARFLEETOP 0x00442bde
tMatrix g_0090b310;

// MATCH-ONLY: the library vector of pointers that m0c stands for (its destructor is the folded
// 0x00571a7a); its begin, end and erase are used.
inline std::vector<void*>& fn_00442c2d_entries(fn_005717f7_vector& v)
{
	return *(std::vector<void*>*)&v;
}

// FUNCTION: STARFLEETOP 0x00442bf0
tShipSystemManager::tShipSystemManager()
{
	m04 = -1;
}

// FUNCTION: STARFLEETOP 0x00442c11
// FUNCTION: STARFLEETOP 0x00442c2d
tShipSystemManager::~tShipSystemManager()
{
	for (std::vector<void*>::iterator it = fn_00442c2d_entries(m0c).begin(); it != fn_00442c2d_entries(m0c).end(); )
	{
		delete *it;
		it = fn_00442c2d_entries(m0c).erase(it);
	}
}
