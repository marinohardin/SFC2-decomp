// Unit:      unsorted/fn_0055CA3E.cpp
// Functions: 0x0055ca3e to 0x0055cbc6, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in nDataStore__tBuffer_00428313.cpp
#include <list>
#include <new>

#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tNewsStory.h"

// The specializations defined further down, declared before their first use.
template<> void std::list< tNewsStory >::clear();
template<> std::list< tNewsStory >::iterator std::list< tNewsStory >::insert( iterator _P, const tNewsStory& _X );

// FUNCTION: STARFLEETOP 0x0055ca3e
nDataStore::tOutput& fn_0055ca3e( nDataStore::tOutput& output, const std::list< tNewsStory >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::list< tNewsStory >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *static_cast< const nDataStore::tStreamable* >( &*i );
	}

	return output;
}

// FUNCTION: STARFLEETOP 0x0055ca94
nDataStore::tInput& fn_0055ca94( nDataStore::tInput& input, std::list< tNewsStory >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		tNewsStory story;
		input >> *static_cast< nDataStore::tStreamable* >( &story );
		value.push_back( story );
	}

	return input;
}

// MATCH-ONLY: the library's members of the news story list, written out as specializations with
// the headers' bodies so that they have source lines in this unit.

namespace std
{

// FUNCTION: STARFLEETOP 0x0055cb3e
template<> void list<tNewsStory>::clear()
{
	erase( begin(), end() );
}

template<> list<tNewsStory>::_Nodeptr list<tNewsStory>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );
template<> void _Construct( tNewsStory* _P, const tNewsStory& _V );

// FUNCTION: STARFLEETOP 0x0055cb65
template<> list<tNewsStory>::iterator list<tNewsStory>::insert( iterator _P, const tNewsStory& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = _Buynode( _S, _Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// FUNCTION: STARFLEETOP 0x0055cb9f
template<> list<tNewsStory>::_Nodeptr list<tNewsStory>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}

// FUNCTION: STARFLEETOP 0x0055cbc6
template<> void _Construct( tNewsStory* _P, const tNewsStory& _V )
{
	new ( (void*)_P ) tNewsStory( _V );
}

}
