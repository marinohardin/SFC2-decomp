// Unit:      unsorted/fn_00463000.cpp
// Functions: 0x00463046 to 0x00463381, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00463046_owner.h"
// The class is in unsorted/fn_00463046_owner.h; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x00463046
int fn_00463046_owner::fn_00463046(int a1)
{
	return fn_004630dd(m_8, 1, a1);
}

#include <new>
#include "unsorted/fn_0045e01d_object.h"
#include "unsorted/fn_00462fd8_elem.h"
#include "unsorted/tShipStrength.h"

// HYPOTHESIS: the queue of 0x0045e01d with its value count after the first index; 0x0046305c is
// its push_back, a copy of 0x005f7a6a. The class and the value's type are not identified.
class fn_0046305c_object : public fn_0045e01d_object
{
public:
	void fn_0046305c( const int& value );

	unsigned int field_10; // HYPOTHESIS: the number of values
};

// FUNCTION: STARFLEETOP 0x0046305c
void fn_0046305c_object::fn_0046305c( const int& value )
{
	if ( (field_0c + field_10) % 1024 == 0 && field_08 <= (field_10 + 1024) / 1024 ) {
		fn_0045e01d( 1 );
	}
	unsigned int off = field_0c + field_10;
	unsigned int block = off / 1024;
	if ( field_08 <= block ) {
		block -= field_08;
	}
	if ( field_04[block] == 0 ) {
		field_04[block] = (fn_0045e01d_value*) operator new( 1024 * sizeof( int ) );
	}
	++field_10;
	int* p = (int*) field_04[block] + off % 1024;
	new( p ) int( value );
}

// HYPOTHESIS: a fill over a range of the elements of 0x00462fd8 through 0x00535877, which takes
// the value by copy.
// FUNCTION: STARFLEETOP 0x004632f5
void fn_004632f5( tShipStrength* first, tShipStrength* last, const tShipStrength& value )
{
	for ( ; first != last; ++first )
		first->fn_00535877( value );
}

// HYPOTHESIS: the backward copy over the same elements.
// FUNCTION: STARFLEETOP 0x00463320
tShipStrength* fn_00463320( tShipStrength* first, tShipStrength* last, tShipStrength* dest )
{
	while ( first != last )
		(--dest)->fn_00535877( *--last );
	return dest;
}

// HYPOTHESIS: the library's _Construct for the element of 0x00462fd8.
// MATCH-ONLY: the element's copy constructor is the body at 0x00535833, which the table names
// as tShipStrength's, so the objects are cast to that class.
namespace std
{
// FUNCTION: STARFLEETOP 0x00463354
template<> void _Construct( fn_00462fd8_elem* _P, const fn_00462fd8_elem& _V )
{
	new ((void*)_P) tShipStrength(*(const tShipStrength*)&_V);
}
}
