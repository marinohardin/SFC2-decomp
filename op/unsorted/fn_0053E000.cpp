// Unit:      unsorted/fn_0053E000.cpp
// Functions: 0x0053e07f to 0x0053e59f, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/tCharacterScore.h"

#include "Common/Database/DatabaseID.h"
#include "Common/DateAndTime.h"

// MATCH-ONLY: the library's copy constructor of std::vector< nDatabase::tID > (0x10-byte elements),
// written out as for the one below.
// FUNCTION: STARFLEETOP 0x0053e07f
template<>
std::vector< nDatabase::tID >::vector( const std::vector< nDatabase::tID >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	nDatabase::tID* last = x._Last;
	nDatabase::tID* src = x._First;
	nDatabase::tID* dst = _First;
	for( ; src != last; ++dst, ++src )
		std::_Construct( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< nDatabase::tID > fn_0053e07f_use( const std::vector< nDatabase::tID >& x )
{
	return x;
}

// MATCH-ONLY: the library's vector assignment for nDatabase::tID, written out as the
// instance's explicit specialization so that it has source lines here. The casts name the
// element's assignment as tDateAndTime's, the same bytes folded at 0x0053e29e.
// FUNCTION: STARFLEETOP 0x0053e0e7
template<>
std::vector< nDatabase::tID >& std::vector< nDatabase::tID >::operator=( const std::vector< nDatabase::tID >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = (iterator)std::copy( (const tDateAndTime*)_X.begin(), (const tDateAndTime*)_X.end(), (tDateAndTime*)_First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; it makes the compiler emit the assignment above out of line.
void fn_0053e0e7_use( std::vector< nDatabase::tID >& a, const std::vector< nDatabase::tID >& b )
{
	a = b;
}

// The compiler's implicit copy assignment of tDateAndTime.
// FUNCTION: STARFLEETOP 0x0053e29e ??4tDateAndTime@@QAEAAV0@ABV0@@Z
//

// MATCH-ONLY: never called; taking the address makes the compiler emit the assignment above.
void fn_0053e29e_use( tDateAndTime& a, const tDateAndTime& b )
{
	tDateAndTime& (tDateAndTime::*assign)( const tDateAndTime& ) = &tDateAndTime::operator=;
	(a.*assign)( b );
}

namespace std
{
template<> inline void _Construct( tCharacterScore* _P, const tCharacterScore& _V );
}

// MATCH-ONLY: the library's copy constructor of std::vector< tCharacterScore > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// 0x0053e4e3 is the library's _Construct for the element.
// FUNCTION: STARFLEETOP 0x0053e2ce
template<>
std::vector< tCharacterScore >::vector( const std::vector< tCharacterScore >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	tCharacterScore* last = x._Last;
	tCharacterScore* src = x._First;
	tCharacterScore* dst = _First;
	for( ; src != last; ++dst, ++src )
		std::_Construct( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< tCharacterScore > fn_0053e2ce_use( const std::vector< tCharacterScore >& x )
{
	return x;
}

// MATCH-ONLY: the library's vector assignment for tCharacterScore, written out as the
// instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x0053e336
template<>
std::vector< tCharacterScore >& std::vector< tCharacterScore >::operator=( const std::vector< tCharacterScore >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; it makes the compiler emit the assignment above out of line.
void fn_0053e336_use( std::vector< tCharacterScore >& a, const std::vector< tCharacterScore >& b )
{
	a = b;
}

// The library's std::_Construct for tCharacterScore, which the copy constructor above calls.
namespace std
{
// FUNCTION: STARFLEETOP 0x0053e4e3
template<> inline void _Construct( tCharacterScore* _P, const tCharacterScore& _V )
{
	new ( (void*)_P ) tCharacterScore( _V );
}
}

// HYPOTHESIS: the compiler's implicit memberwise assignment, written out so that the vector
// assignment above calls it out of line.
// FUNCTION: STARFLEETOP 0x0053e510
tCharacterScore& tCharacterScore::operator=( const tCharacterScore& other )
{
	*(nDataStore::tStreamable*)this = other;
	m_0c = other.m_0c;
	m_10 = other.m_10;
	return *this;
}
