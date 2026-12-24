// Unit:      unsorted/fn_005658B1.cpp
// Functions: 0x005658b1 to 0x005658b1, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPoliticalTensionMatrix.h"

// The library's vector destructor (<vector>) for the 0x60-byte matrix; 0x0056571c and 0x00565993
// destroy their local vector of matrices with it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005658b1
template<> std::vector<tPoliticalTensionMatrix>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
void fn_005658b1_use( std::vector<tPoliticalTensionMatrix>* matrices )
{
	matrices->~vector();
}
