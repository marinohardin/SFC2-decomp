// Unit:      unsorted/fn_00588205.cpp
// Functions: 0x00588205 to 0x00588584, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tSpecEntry.h"
#include "unsorted/tFighterSpecEntry.h"

// HYPOTHESIS: the 0x304-byte elements with a virtual destructor are tSpecEntry.
// FUNCTION: STARFLEETOP 0x0058854c
template<> std::vector< tSpecEntry >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// HYPOTHESIS: the 0x138-byte elements with a virtual destructor are tFighterSpecEntry.
// FUNCTION: STARFLEETOP 0x00588584
template<> std::vector< tFighterSpecEntry >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructors above.
void fn_0058854c_use( std::vector< tSpecEntry >* entries )
{
	entries->~vector();
}

void fn_00588584_use( std::vector< tFighterSpecEntry >* entries )
{
	entries->~vector();
}
