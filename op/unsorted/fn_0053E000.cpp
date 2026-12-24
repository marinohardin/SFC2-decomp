// Unit:      unsorted/fn_0053E000.cpp
// Functions: 0x0053e07f to 0x0053e59f, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/tCharacterScore.h"

#include "Common/Database/DatabaseID.h"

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

// The library's std::_Construct for tCharacterScore, which the copy constructor above calls.
namespace std
{
// FUNCTION: STARFLEETOP 0x0053e4e3
template<> inline void _Construct( tCharacterScore* _P, const tCharacterScore& _V )
{
	new ( (void*)_P ) tCharacterScore( _V );
}
}
