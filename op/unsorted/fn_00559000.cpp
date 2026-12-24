// Unit:      unsorted/fn_00559000.cpp
// Functions: 0x00559047 to 0x00559129, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the library allocator's construct() instantiation for nDatabase::tID.
// HYPOTHESIS: the original calls 0x00559129, a constructor the table names tID but which is not
// the one at 0x006fa410 that this calls; which constructor it is has not been recovered.
// FUNCTION: STARFLEETOP 0x005590fc
void fn_005590fc(nDatabase::tID* _P, int32u _V)
{
	new ((void*)_P) nDatabase::tID(_V);
}
