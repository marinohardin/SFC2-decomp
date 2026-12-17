// Unit:      unsorted/fn_00573220.cpp
// Functions: 0x00573220 to 0x0057362c, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNewsStory.h"
#include <vector>

// The library's vector destructor for news stories (0x80-byte elements destroyed through their
// virtual destructor); the news procedures fill such vectors.
// FUNCTION: STARFLEETOP 0x005735f4
template<> std::vector< tNewsStory >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; the callers of the instantiation above live in other units, and
// this makes VC6 emit it out of line here.
void fn_005735f4_use( std::vector< tNewsStory >* stories )
{
	stories->~vector();
}
