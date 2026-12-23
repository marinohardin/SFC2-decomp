// Unit:      unsorted/fn_0053E000.cpp
// Functions: 0x0053e07f to 0x0053e59f, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/tCharacterScore.h"

// HYPOTHESIS: the out-of-line element copy construction 0x0053e4e3 (the library's _Construct).
void fn_0053e4e3( tCharacterScore* dst, const tCharacterScore& src );

// MATCH-ONLY: the library's copy constructor of std::vector< tCharacterScore > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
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
		fn_0053e4e3( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< tCharacterScore > fn_0053e2ce_use( const std::vector< tCharacterScore >& x )
{
	return x;
}
