// Unit:      unsorted/fn_0054AD3E.cpp
// Functions: 0x0054ad3e to 0x0054afd5, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#include <vector>
#include "unsorted/tMetaMapHex.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054af61_owner
{
public:
	int fn_0054af61(int a1);
	int fn_0054afd5(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// Defined below, at their own addresses.
template<> void std::vector< tMetaMapHex >::reserve( size_type _N );
template<> std::vector< tMetaMapHex >::iterator std::vector< tMetaMapHex >::erase( iterator first, iterator last );

// FUNCTION: STARFLEETOP 0x0054ad3e
tSmartPtr<nSwitch::tAddress>::tSmartPtr( const tSmartPtr& copy ) : tConstSmartPtr<nSwitch::tAddress>( copy )
{
}

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054ad5b
template<> tOutput& operator<<( tOutput& output, const std::vector< tMetaMapHex >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tMetaMapHex >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the push_back is
// called by the name of its out-of-line copy, 0x0054af61.
// FUNCTION: STARFLEETOP 0x0054add0
template<> tInput& operator>>( tInput& input, std::vector< tMetaMapHex >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tMetaMapHex type( false );
		input >> type;
		((fn_0054af61_owner*)&value)->fn_0054af61( (int)&type );
	}

	return input;
}

}

void fn_0054b24c(tMetaMapHex* _P, const tMetaMapHex& _V);

// MATCH-ONLY: the original's construct() for this element is fn_0054b24c; the library's _Construct
// forwards to it.
namespace std { template<> inline void _Construct( tMetaMapHex* _P, const tMetaMapHex& _V ) { fn_0054b24c( _P, _V ); } }

// The library's vector::reserve for tMetaMapHex.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054ae86
template<> void std::vector< tMetaMapHex >::reserve( size_type _N )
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

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0054ae86_use( std::vector< tMetaMapHex >& v, unsigned int n )
{
	v.reserve( n );
}

// FUNCTION: STARFLEETOP 0x0054af61
int fn_0054af61_owner::fn_0054af61(int a1)
{
	return fn_0054afd5(m_8, 1, a1);
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fd7e.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054af72
template<>
std::vector< tMetaMapHex >::iterator std::vector< tMetaMapHex >::erase( iterator first, iterator last )
{
	tMetaMapHex *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0054af72_use( std::vector< tMetaMapHex >& v )
{
	tMetaMapHex* (std::vector< tMetaMapHex >::*range_erase)( tMetaMapHex*, tMetaMapHex* ) = &std::vector< tMetaMapHex >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// The library's vector::insert( iterator, size_type, const T& ) for tMetaMapHex.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054afd5
template<> void std::vector< tMetaMapHex >::insert( iterator _P, size_type _M, const tMetaMapHex& _X )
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
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x0054afd5 is inline, and this makes VC6 emit it.
void fn_0054afd5_use( std::vector< tMetaMapHex >* v, const tMetaMapHex& value )
{
	void (std::vector< tMetaMapHex >::*insert)( tMetaMapHex*, unsigned int, const tMetaMapHex& ) = &std::vector< tMetaMapHex >::insert;
	(v->*insert)( v->end(), 1, value );
}
