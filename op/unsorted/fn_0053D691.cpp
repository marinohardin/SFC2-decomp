// Unit:      unsorted/fn_0053D691.cpp
// Functions: 0x0053d691 to 0x0053de08, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionProfile.h"
#include <vector>
#include <new>

// FUNCTION: STARFLEETOP 0x0053d691
template<> std::vector< nDatabase::tID >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// FUNCTION: STARFLEETOP 0x0053d6c6
template<> std::vector< tTeamInfo >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// FUNCTION: STARFLEETOP 0x0053db1d
template<> void std::vector< tTeamInfo >::push_back( const tTeamInfo& _X )
{
	insert( end(), _X );
}

// The library's std::_Construct instantiation for tTeamInfo (allocator::construct calls it).
namespace std {
// FUNCTION: STARFLEETOP 0x0053de08
template<> inline void _Construct( tTeamInfo* _P, const tTeamInfo& _V )
{
	new ( (void*)_P ) tTeamInfo( _V );
}
}

// MATCH-ONLY: never called; the callers of the instantiations above live in other units, and
// this makes VC6 emit them out of line here.
void fn_0053d691_use( std::vector< nDatabase::tID >* ids, std::vector< tTeamInfo >* teams, const tTeamInfo& team )
{
	teams->push_back( team );
	teams->~vector();
	ids->~vector();
}
