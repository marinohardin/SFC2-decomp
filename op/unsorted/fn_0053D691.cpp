#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp (0x00428313)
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
#include "Common/DataStore/DataStoreInput.h"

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

namespace std { template<> void _Construct( tTeamInfo* _P, const tTeamInfo& _V ); }

template<> void std::vector< nDatabase::tID >::reserve( size_type _N );
template<> void std::vector< tTeamInfo >::reserve( size_type _N );
template<> void std::vector< tTeamInfo >::push_back( const tTeamInfo& _X );
template<> std::vector< tTeamInfo >::iterator std::vector< tTeamInfo >::erase( iterator _F, iterator _L );

// HYPOTHESIS: the template stream operator for a vector. The symbol names tMissionInfo elements,
// but every callee is that of a vector of tIDs.
// MATCH-ONLY: the casts name the vector of tIDs and the clear (0x0042b0fd) the original calls.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053d754
template<>
tInput& operator>>( tInput& input, std::vector< tMissionProfile::tMissionInfo >& value )
{
	std::vector< nDatabase::tID >& ids = *(std::vector< nDatabase::tID >*)&value;
	((fn_0042b0fd_owner*)&value)->clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	ids.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		nDatabase::tID type;
		input >> type;
		ids.push_back( type );
	}

	return input;
}

// FUNCTION: STARFLEETOP 0x0053d847
template<>
tInput& operator>>( tInput& input, std::vector< tTeamInfo >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tTeamInfo type;
		input >> type;
		value.push_back( type );
	}

	return input;
}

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

// The library's vector::reserve for tTeamInfo.
// FUNCTION: STARFLEETOP 0x0053da42
template<> void std::vector< tTeamInfo >::reserve( size_type _N )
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

template<> void std::vector< tTeamInfo >::insert( iterator _P, size_type _M, const tTeamInfo& _X );

// FUNCTION: STARFLEETOP 0x0053db1d
template<> void std::vector< tTeamInfo >::push_back( const tTeamInfo& _X )
{
	insert( end(), _X );
}

// HYPOTHESIS: 0x0053de56 is tTeamInfo's copy assignment; its own body is not claimed.
class fn_0053de56_owner
{
public:
	fn_0053de56_owner& fn_0053de56( const fn_0053de56_owner& other );
};

namespace std { template<> void _Construct( tTeamInfo* _P, const tTeamInfo& _V ); }

inline void fn_00571e33_construct( tTeamInfo* p, const tTeamInfo& v )
{
	std::_Construct( p, v );
}

inline void fn_00571e33_assign( tTeamInfo* p, const tTeamInfo& v )
{
	( (fn_0053de56_owner*)p )->fn_0053de56( *(const fn_0053de56_owner*)&v );
}

#include "unsorted/fn_00571e33_insert.h"

// MATCH-ONLY: the library's std::copy, assigning through the name the tree gives 0x0053de56.
inline tTeamInfo* fn_0053db2e_copy( const tTeamInfo* _F, const tTeamInfo* _L, tTeamInfo* _X )
{
	for( ; _F != _L; ++_X, ++_F )
		fn_00571e33_assign( _X, *_F );
	return _X;
}

// HYPOTHESIS: the library's vector::erase( first, last ) for tTeamInfo.
// FUNCTION: STARFLEETOP 0x0053db2e
template<>
std::vector< tTeamInfo >::iterator std::vector< tTeamInfo >::erase( iterator _F, iterator _L )
{
	iterator _S = fn_0053db2e_copy( _L, _Last, _F );
	_Destroy( _S, _Last );
	_Last = _S;
	return _F;
}

// FUNCTION: STARFLEETOP 0x0053db91
template<> void std::vector< tTeamInfo >::insert( iterator _P, size_type _M, const tTeamInfo& _X )
{
	FN_00571E33_INSERT_BODY( tTeamInfo, _First, _Last, _End, size(), _P, _M, _X )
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
	teams->reserve( 1 );
	teams->~vector();
	ids->~vector();
}
