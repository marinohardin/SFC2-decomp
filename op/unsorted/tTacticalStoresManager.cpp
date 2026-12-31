// Unit:      unsorted/tTacticalStoresManager.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tTacticalStoresManager.h"

// HYPOTHESIS: a global tMatrix at 0x0090b2c8; its name is not known.
// FUNCTION: STARFLEETOP 0x00441d49
// FUNCTION: STARFLEETOP 0x00441d5a
tMatrix g_0090b2c8;

// MATCH-ONLY: the library vector of pointers that m0c stands for (its destructor is the folded
// 0x00571a7a); its begin and end are used.
inline std::vector<void*>& fn_00441da9_entries(fn_005717f7_vector& v)
{
	return *(std::vector<void*>*)&v;
}

// FUNCTION: STARFLEETOP 0x00441d6c
tTacticalStoresManager::tTacticalStoresManager()
{
	m04 = -1;
}

// FUNCTION: STARFLEETOP 0x00441d8d
// FUNCTION: STARFLEETOP 0x00441da9
tTacticalStoresManager::~tTacticalStoresManager()
{
	for (std::vector<void*>::iterator it = fn_00441da9_entries(m0c).begin(); it != fn_00441da9_entries(m0c).end(); ++it)
		delete *it;
	m0c.fn_005ff7ac();
}
