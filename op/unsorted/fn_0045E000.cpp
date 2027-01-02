// Unit:      unsorted/fn_0045E000.cpp
// Functions: 0x0045e01d to 0x0045e38f, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define LOGIC_ERROR_CONSTRUCTOR_CLAIMED
#include "unsorted/logic_error.h"
#include <algorithm>
#include <new>

#include "unsorted/fn_0045e01d_object.h"
#include "unsorted/tCampaignState.h"
















// MATCH-ONLY: the library's uninitialized copy and fill, which the original inlined.
inline fn_0045e01d_value** fn_0045e01d_copy( fn_0045e01d_value** first, fn_0045e01d_value** last, fn_0045e01d_value** dest )
{
	for ( ; first != last; ++dest, ++first ) {
		*dest = *first;
	}
	return dest;
}

// MATCH-ONLY: as fn_0045e01d_copy.
inline void fn_0045e01d_fill( fn_0045e01d_value** dest, unsigned int n, fn_0045e01d_value* value )
{
	for ( ; 0 < n; --n, ++dest ) {
		*dest = value;
	}
}

// FUNCTION: STARFLEETOP 0x0045e01d
void fn_0045e01d_object::fn_0045e01d( unsigned int count )
{
	if ( 0xfffff - field_08 < count ) {
		fn_0045e12d();
	}
	unsigned int inc = field_08 / 2;
	if ( inc < 8 ) {
		inc = 8;
	}
	if ( count < inc && field_08 <= 0xfffff - inc ) {
		count = inc;
	}
	unsigned int boff = field_0c / 1024;
	int bytes = ( field_08 + count ) * sizeof( fn_0045e01d_value* );
	if ( bytes < 0 ) {
		bytes = 0;
	}
	fn_0045e01d_value** newmap = (fn_0045e01d_value**) operator new( bytes );
	fn_0045e01d_value** p = fn_0045e01d_copy( field_04 + boff, field_04 + field_08, newmap + boff );
	if ( boff <= count ) {
		p = fn_0045e01d_copy( field_04, field_04 + boff, p );
		fn_0045e01d_fill( p, count - boff, 0 );
		fn_0045e01d_fill( newmap, boff, 0 );
	} else {
		fn_0045e01d_copy( field_04, field_04 + count, p );
		p = fn_0045e01d_copy( field_04 + count, field_04 + boff, newmap );
		fn_0045e01d_fill( p, count, 0 );
	}
	operator delete( field_04 );
	field_04 = newmap;
	field_08 += count;
}

// The deque's report of a length over its limit. MATCH-ONLY: the class the analysis files it under
// is the exception it throws.
// FUNCTION: STARFLEETOP 0x0045e12d
void fn_0045e01d_object::fn_0045e12d()
{
	throw std::length_error( "deque<T> too long" );
}

// The library's exception classes (unsorted/logic_error.h), emitted here by the throw above.
// FUNCTION: STARFLEETOP 0x0045e187
inline std::logic_error::logic_error( const string& message ) : ::exception( "" ), _Str( message )
{
}

// FUNCTION: STARFLEETOP 0x0045e1eb
inline void std::logic_error::_Doraise() const
{
	throw *this;
}

// FUNCTION: STARFLEETOP 0x0045e245
// FUNCTION: STARFLEETOP 0x0045e208
inline std::logic_error::~logic_error()
{
}

// FUNCTION: STARFLEETOP 0x0045e261 ??0logic_error@std@@QAE@ABV01@@Z

// FUNCTION: STARFLEETOP 0x0045e318
// FUNCTION: STARFLEETOP 0x0045e2be
inline std::length_error::~length_error()
{
}

// FUNCTION: STARFLEETOP 0x0045e2fb
inline void std::length_error::_Doraise() const
{
	throw *this;
}

// The implicit copy constructor, which the copy thrown by _Doraise calls.
// FUNCTION: STARFLEETOP 0x0045e334 ??0length_error@std@@QAE@ABV01@@Z

// The library's copy_backward and copy over the queue of names at tCampaignState+0x1114.
namespace std
{

// FUNCTION: STARFLEETOP 0x0045e34c
template<> c_0045dece_iterator copy_backward( c_0045dece_iterator _F, c_0045dece_iterator _L, c_0045dece_iterator _X )
{
	// MATCH-ONLY: the source is named in both copies, as the original takes its address first.
	while ( _F != _L )
	{
		--_L;
		--_X;
		const char *&name = *_L;
		*_X = name;
	}
	return ( _X );
}

// FUNCTION: STARFLEETOP 0x0045e38f
template<> c_0045dece_iterator copy( c_0045dece_iterator _F, c_0045dece_iterator _L, c_0045dece_iterator _X )
{
	for ( ; _F != _L; ++_X, ++_F )
	{
		const char *&name = *_F;
		*_X = name;
	}
	return ( _X );
}

}
