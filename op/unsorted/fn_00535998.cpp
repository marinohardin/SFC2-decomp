// Unit:      unsorted/fn_00535998.cpp
// Functions: 0x00535998 to 0x00535de0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_READ_INT32U
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp
#include <vector>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_00463046_owner.h"
#include "unsorted/tShipStrength.h"

namespace nDataStore
{

// MATCH-ONLY: operator>>( int32u& ) is declared inline in Common/DataStore, so the compiler emits its
// out-of-line copy (0x00535998) only for a use it cannot inline; this pointer is that use.
tInput& (tInput::*gEmitInputReadInt32u)( int32u& ) = &tInput::operator>>;

// HYPOTHESIS: the linker folded the 4-byte readers here; tPlayingTeamInfo::StreamIn (0x0053e70e)
// calls it as the int32u one, which it also expands inline.
// FUNCTION: STARFLEETOP 0x00535998
tInput& tInput::operator>>( int32u& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

}

#include "unsorted/fn_004630dd_insert.h"

// The library's vector::resize (here) and vector::erase (below) for tShipStrength.
// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
template<> std::vector< tShipStrength >::iterator std::vector< tShipStrength >::erase( iterator _F, iterator _L );

// FUNCTION: STARFLEETOP 0x005359b6
template<> void std::vector< tShipStrength >::resize( size_type _N, const tShipStrength& _X )
{
	if( size() < _N )
		insert( end(), _N - size(), _X );
	else if( _N < size() )
		erase( begin() + _N, end() );
}

// MATCH-ONLY: never called; this makes VC6 emit resize, which is a specialization.
void fn_005359b6_use( std::vector< tShipStrength >* v, const tShipStrength& value )
{
	void (std::vector< tShipStrength >::*resize)( unsigned int, tShipStrength const& ) = &std::vector< tShipStrength >::resize;
	(v->*resize)( 1, value );
}

#include "unsorted/fn_00535a23_owner.h"

// FUNCTION: STARFLEETOP 0x00535a23
int fn_00535a23_owner::fn_00535a23(int a1, int a2)
{
	fn_00535c7d(m_4, m_8);
	return fn_00535a47(m_4, a1, a2);
}

// HYPOTHESIS: the library's copy over tShipStrengths.
tShipStrength* fn_00535daf( tShipStrength* first, tShipStrength* last, tShipStrength* dest );

// The library's vector::insert( iterator, const_iterator, const_iterator ) for tShipStrength.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the library's copy
// and copy_backward are called by the names their copies are claimed under.
// FUNCTION: STARFLEETOP 0x00535a47
template<> void std::vector< tShipStrength >::insert( iterator _P, const_iterator _F, const_iterator _L )
{
	size_type _M = 0;
	_Distance( _F, _L, _M );
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Q = _Ucopy( _F, _L, _Q );
		_Ucopy( _P, _Last, _Q );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ucopy( _F + ( _Last - _P ), _L, _Last );
		fn_00535daf( (iterator)_F, (iterator)_F + ( _Last - _P ), _P );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		fn_00463320( _P, _Last - _M, _Last );
		fn_00535daf( (iterator)_F, (iterator)_L, _P );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; this makes VC6 emit the insert above, which is a specialization.
void fn_00535a47_use( std::vector< tShipStrength >* v, const tShipStrength* first, const tShipStrength* last )
{
	void (std::vector< tShipStrength >::*insert)( tShipStrength*, const tShipStrength*, const tShipStrength* ) = &std::vector< tShipStrength >::insert;
	(v->*insert)( v->end(), first, last );
}

// FUNCTION: STARFLEETOP 0x00535c7d
template<> std::vector< tShipStrength >::iterator std::vector< tShipStrength >::erase( iterator _F, iterator _L )
{
	iterator _S = fn_00535daf( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}

namespace nDataStore
{

// HYPOTHESIS: the element is tShipStrength, as for the input operator at 0x00535d1b.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00535cc2
template<> tOutput& operator<<( tOutput& output, const std::vector< tShipStrength >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tShipStrength >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

}

// HYPOTHESIS: the input operator of a vector of tShipStrength; the vector's out-of-line members
// keep the names of the shape-only classes that hold them.
// FUNCTION: STARFLEETOP 0x00535d1b
nDataStore::tInput& fn_00535d1b( nDataStore::tInput& input, std::vector< tShipStrength >& value )
{
	((fn_00535a23_owner*)&value)->fn_00535c7d( (int)value.begin(), (int)value.end() );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_00535a23_owner*)&value)->fn_00535de0( size );

	for( int i = 0; i < size; i++ )
	{
		tShipStrength type;
		input >> type;
		((fn_00463046_owner*)&value)->fn_00463046( (int)&type );
	}

	return input;
}

// HYPOTHESIS: the library's copy over tShipStrengths; its element assignment is the by-value
// member at 0x00535877.
// FUNCTION: STARFLEETOP 0x00535daf
tShipStrength* fn_00535daf( tShipStrength* first, tShipStrength* last, tShipStrength* dest )
{
	for( ; first != last; ++dest, ++first )
		dest->fn_00535877( *first );
	return dest;
}

// The library's vector::reserve for tShipStrength.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00535de0
template<> void std::vector< tShipStrength >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		_Ucopy(_First, _Last, _S);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

// MATCH-ONLY: never called; this makes VC6 emit the reserve above, which is a specialization.
void fn_00535de0_use( std::vector< tShipStrength >* v )
{
	v->reserve( 1 );
}

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global not identified yet; 0x004bd431 is its destructor.
// FUNCTION: STARFLEETOP 0x00535eb5
void fn_00535eb5()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x00535ec6
tMatrix g_00c31f60;

// HYPOTHESIS: the atexit registration of a global not identified yet; 0x004bd431 is its destructor.
// FUNCTION: STARFLEETOP 0x00535eed
void fn_00535eed()
{
	atexit(fn_004bd431);
}
