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

#include "unsorted/fn_0046305c_object.h"
// The class is in unsorted/fn_0046305c_object.h; empty lines keep the line numbers.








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

#include <vector>

void fn_004632f5( tShipStrength* first, tShipStrength* last, const tShipStrength& value );
tShipStrength* fn_00463320( tShipStrength* first, tShipStrength* last, tShipStrength* dest );

// MATCH-ONLY: the element is destroyed through its vtable's first slot, as a tShipStrength is, so
// the object is cast to that class, as in the _Construct at 0x00463354.
namespace std
{
template<> inline void _Destroy( fn_00462fd8_elem* _P )
{
	((tShipStrength*)_P)->~tShipStrength();
}
}

// The library's vector::insert( iterator, size_type, const T& ) for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the library's fill
// and copy_backward are called by the names their copies are claimed under.
// FUNCTION: STARFLEETOP 0x004630dd
template<> void std::vector< fn_00462fd8_elem >::insert( iterator _P, size_type _M, const fn_00462fd8_elem& _X )
{
	if( _End - _Last < _M )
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
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fn_004632f5( (tShipStrength*)_P, (tShipStrength*)_Last, (const tShipStrength&)_X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		fn_00463320( (tShipStrength*)_P, (tShipStrength*)( _Last - _M ), (tShipStrength*)_Last );
		fn_004632f5( (tShipStrength*)_P, (tShipStrength*)( _P + _M ), (const tShipStrength&)_X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x004630dd is inline, and this makes VC6 emit it.
void fn_004630dd_use( std::vector< fn_00462fd8_elem >* v, const fn_00462fd8_elem& value )
{
	void (std::vector< fn_00462fd8_elem >::*insert)( fn_00462fd8_elem*, unsigned int, const fn_00462fd8_elem& ) = &std::vector< fn_00462fd8_elem >::insert;
	(v->*insert)( v->end(), 1, value );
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

#include <algorithm>
#include "unsorted/fn_004635ea_Object.h"
#include "unsorted/fn_00463381_elem.h"

void fn_00463438( fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object* );
// HYPOTHESIS: the library's _Insertion_sort_1 for the same record.
void fn_00483f4a( fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object* );

// HYPOTHESIS: the library's _Sort_0 (<algorithm>) for the names 0x004629b7 lists; the last argument
// only carries the type.
// MATCH-ONLY: the names are cast to the record the sort's other parts are claimed on.
// FUNCTION: STARFLEETOP 0x00463381
void fn_00463381( fn_00463381_elem *first, fn_00463381_elem *last, fn_00463381_elem *type )
{
	fn_004635ea_Object* _F = (fn_004635ea_Object*)first;
	fn_004635ea_Object* _L = (fn_004635ea_Object*)last;
	if (_L - _F <= std::_SORT_MAX)
		fn_00483f4a( _F, _L, (fn_004635ea_Object*)0 );
	else
	{
		fn_00463438( _F, _L, (fn_004635ea_Object*)0 );
		fn_00483f4a( _F, _F + std::_SORT_MAX, (fn_004635ea_Object*)0 );
		for (fn_004635ea_Object* _M = _F + std::_SORT_MAX; _M != _L; ++_M)
			std::_Unguarded_insert( _M, fn_004635ea_Object( *_M ) );
	}
}
