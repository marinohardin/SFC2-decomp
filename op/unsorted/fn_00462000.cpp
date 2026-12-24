// Unit:      unsorted/fn_00462000.cpp
// Functions: 0x00462fd2 to 0x00462fd8, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>
// HYPOTHESIS: the type of this global is unknown.
extern char g_0090d340;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_0090d340.
// FUNCTION: STARFLEETOP 0x00462fd2
char *fn_00462fd2()
{
	return &g_0090d340;
}

#include "unsorted/tShipStrength.h"








// The game's out-of-line copy of the library's vector copy constructor (<vector>) for tShipStrength,
// whose copy constructor (0x00535833) its _Construct (0x00463354) calls; 0x00529b9e copies such a vector.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00462fd8
template<> std::vector< tShipStrength >::vector( const std::vector< tShipStrength >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void *)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: makes the unit emit the specialization above.
std::vector< tShipStrength > fn_00462fd8_user( const std::vector< tShipStrength >& v )
{
	return v;
}
