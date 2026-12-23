// Unit:      unsorted/fn_0053D691.cpp
// Functions: 0x0053d691 to 0x0053de08, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionProfile.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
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

// HYPOTHESIS: the SDK's template stream operator for vectors, instanced for the vector of tIDs
// that fn_0042b0fd_owner stands for; the body is the template's.
// FUNCTION: STARFLEETOP 0x0053d6fe
nDataStore::tOutput &fn_0053d6fe( nDataStore::tOutput &output, const fn_0042b0fd_owner &value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( const nDatabase::tID *i = value.m_04;
		 i != value.m_08;
		 i++ )
	{
		output << *i;
	}

	return output;
}

// FUNCTION: STARFLEETOP 0x0053d988
template<> void std::vector< nDatabase::tID >::reserve( size_type _N )
{
	if( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void *)0 );
		_Ucopy( _First, _Last, _S );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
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
	ids->reserve( 1 );
	teams->~vector();
	ids->~vector();
}
