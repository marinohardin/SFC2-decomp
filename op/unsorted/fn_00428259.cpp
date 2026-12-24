// Unit:      unsorted/fn_00428259.cpp
// Functions: 0x00428259 to 0x00428259, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tTransporterHoldItem.h"

// MATCH-ONLY: declared only, so that the library's _Construct (0x004282c7) stays a call.
namespace std { template<> void _Construct( tTransporterHoldItem* _P, const tTransporterHoldItem& _V ); }

// The game's out-of-line copy of the library's vector copy constructor (<vector>) for the hold items.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00428259
template<> std::vector< tTransporterHoldItem >::vector( const std::vector< tTransporterHoldItem >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void *)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: makes the unit emit the specialization above; its caller is claimed elsewhere.
std::vector< tTransporterHoldItem > fn_00428259_user( const std::vector< tTransporterHoldItem >& v )
{
	return v;
}
