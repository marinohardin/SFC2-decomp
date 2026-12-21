// Unit:      unsorted/fn_0056789B.cpp
// Functions: 0x0056789b to 0x0056789b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPreparedMissions.h"

// The library's destructor of the vector of prepared missions.
// FUNCTION: STARFLEETOP 0x0056789b
template<> std::vector<tPreparedMissions>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: serves 0x0056789b; no original address. VC6 emits an explicit specialization of a
// member only when something refers to it.
void fn_0056789b_use( std::vector<tPreparedMissions> &missions )
{
	missions.~vector();
}
