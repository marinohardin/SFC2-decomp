//	fn_0070d6d0_insert.h: the insert of the storage's vector of blocks, with what it expands, for the units that emit a copy.
// Evidence:  library (STL)

#ifndef fn_0070d6d0_insert_h
#define fn_0070d6d0_insert_h 1

#include <vector>
#include "Common/Database/Database.h"

typedef std::vector<nDatabase::tStreamDatabaseStorage::tBlock> fn_0070dc60_vector;

// The library's _Construct for one block, which the members below call; defined at 0x0070dd70.
namespace std
{
template<> inline void _Construct( nDatabase::tStreamDatabaseStorage::tBlock* _P,
	const nDatabase::tStreamDatabaseStorage::tBlock& _V );
}

// The two members the insert expands; defined at 0x0070dc60 and 0x0070dca0.
template<> inline fn_0070dc60_vector::iterator fn_0070dc60_vector::_Ucopy( const_iterator _F, const_iterator _L, iterator _P );
template<> inline void fn_0070dc60_vector::_Ufill( iterator _F, size_type _N, const nDatabase::tStreamDatabaseStorage::tBlock& _X );

// FUNCTION: STARFLEETOP 0x0070d6d0
template<> inline void fn_0070dc60_vector::insert( iterator _P, size_type _M, const nDatabase::tStreamDatabaseStorage::tBlock& _X )
{
	if ( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// FUNCTION: STARFLEETOP 0x0070dc60
template<> inline fn_0070dc60_vector::iterator fn_0070dc60_vector::_Ucopy( const_iterator _F, const_iterator _L, iterator _P )
{
	for ( ; _F != _L; ++_P, ++_F )
		allocator.construct( _P, *_F );
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x0070dca0
template<> inline void fn_0070dc60_vector::_Ufill( iterator _F, size_type _N, const nDatabase::tStreamDatabaseStorage::tBlock& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		allocator.construct( _F, _X );
}

namespace std
{
// FUNCTION: STARFLEETOP 0x0070dd30
template<> inline nDatabase::tStreamDatabaseStorage::tBlock* copy( nDatabase::tStreamDatabaseStorage::tBlock* _F,
	nDatabase::tStreamDatabaseStorage::tBlock* _L, nDatabase::tStreamDatabaseStorage::tBlock* _X )
{
	for ( ; _F != _L; ++_X, ++_F )
		*_X = *_F;
	return ( _X );
}

// FUNCTION: STARFLEETOP 0x0070dd70
template<> inline void _Construct( nDatabase::tStreamDatabaseStorage::tBlock* _P,
	const nDatabase::tStreamDatabaseStorage::tBlock& _V )
{
	new ( (void*)_P ) nDatabase::tStreamDatabaseStorage::tBlock( _V );
}

}

#endif	// fn_0070d6d0_insert_h
