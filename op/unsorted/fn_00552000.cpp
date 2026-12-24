#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define tAICharacterParameters_IMPLICIT_DESTRUCTOR	// MATCH-ONLY: see the header
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_00552000.cpp
// Functions: 0x00552153 to 0x005529d7, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICharacterParameters.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include <vector>
#include <new>

// The vector's range members below are defined further down; they are specialised before assign uses them.
template<> std::vector<tAICharacterParameters>::iterator std::vector<tAICharacterParameters>::erase( iterator _F, iterator _L );
template<> void std::vector<tAICharacterParameters>::insert( iterator _P, const_iterator _F, const_iterator _L );

// The element's construction is claimed below, at 0x00552793.
namespace std
{
template<> inline void _Construct( tAICharacterParameters * _P, const tAICharacterParameters & _V );
}

// MATCH-ONLY: the library's vector copy constructor, written out so that the claim has a line of
// its own; inline, since other units take the library's copy of it.
// FUNCTION: STARFLEETOP 0x00552153
template<>
inline std::vector< tAICharacterParameters >::vector( const std::vector< tAICharacterParameters >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the copy constructor.
#pragma inline_depth( 0 )
void fn_emit_00552153( void *p, const std::vector< tAICharacterParameters >& v )
{
	new ( p ) std::vector< tAICharacterParameters >( v );
}
#pragma inline_depth()

// MATCH-ONLY: the library's vector destructor, written out so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x005521be
template<>
inline std::vector< tAICharacterParameters >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the destructor.
#pragma inline_depth( 0 )
void fn_emit_005521be( std::vector< tAICharacterParameters > *v )
{
	v->~vector();
}
#pragma inline_depth()

// The library's vector assignment, written out as a specialization so the copy's body sits here.
// FUNCTION: STARFLEETOP 0x005521f3
template<> std::vector<tAICharacterParameters>& std::vector<tAICharacterParameters>::operator=( const std::vector<tAICharacterParameters>& _X )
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

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_005521f3_use( std::vector<tAICharacterParameters> * parameters, const std::vector<tAICharacterParameters> & other )
{
	*parameters = other;
}

// FUNCTION: STARFLEETOP 0x005523cb
template<> void std::vector<tAICharacterParameters>::assign( const_iterator _F, const_iterator _L )
{
	erase( begin(), end() );
	insert( begin(), _F, _L );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_005523cb_use( std::vector<tAICharacterParameters> * parameters, const tAICharacterParameters * first, const tAICharacterParameters * last )
{
	parameters->assign( first, last );
}

// FUNCTION: STARFLEETOP 0x005523ef
template<> void std::vector<tAICharacterParameters>::insert( iterator _P, const_iterator _F, const_iterator _L )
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
		copy( _F, _F + ( _Last - _P ), _P );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		copy( _F, _L, _P );
		_Last += _M;
	}
}

// FUNCTION: STARFLEETOP 0x0055264f
template<> std::vector<tAICharacterParameters>::iterator std::vector<tAICharacterParameters>::erase( iterator _F, iterator _L )
{
	iterator _S = copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return _F;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0055264f_use( std::vector<tAICharacterParameters> * parameters )
{
	parameters->erase( parameters->begin(), parameters->end() );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_005523ef_use( std::vector<tAICharacterParameters> * parameters, const tAICharacterParameters * first, const tAICharacterParameters * last )
{
	parameters->insert( parameters->begin(), first, last );
}

namespace nDataStore
{
// The SDK's stream operator for a vector, declared as a friend of tOutput in its header and
// defined in DataStoreOutput.cpp.
template< class tType >
tOutput& operator<<( tOutput& output, const std::vector< tType >& value );

// The game's instantiation for the parameters of the AI characters.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005526a6
template<> tOutput& operator<<( tOutput& output, const std::vector< tAICharacterParameters >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tAICharacterParameters >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

};

// The vector members the stream operator below uses are defined further down.
template<> void std::vector<tAICharacterParameters>::reserve( size_type _N );
template<> void std::vector<tAICharacterParameters>::push_back( const tAICharacterParameters & _X );

namespace nDataStore
{
// The SDK's stream operator for a vector, defined in DataStoreInput.cpp.
template< class tType >
tInput& operator>>( tInput& input, std::vector< tType >& value );

// The game's instantiation for the parameters of the AI characters.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005526ff
template<> tInput& operator>>( tInput& input, std::vector< tAICharacterParameters >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tAICharacterParameters type;
		input >> type;
		value.push_back( type );
	}

	return input;
}

};

// The library's std::_Construct instantiation for tAICharacterParameters (allocator::construct calls it).
namespace std {
// FUNCTION: STARFLEETOP 0x00552793
template<> inline void _Construct( tAICharacterParameters * _P, const tAICharacterParameters & _V )
{
	new ( (void *)_P ) tAICharacterParameters( _V );
}
}

// The implicit destructor of tAICharacterParameters.
// FUNCTION: STARFLEETOP 0x005527c0 ??1tAICharacterParameters@@UAE@XZ

// The implicit assignment operator of tAICharacterParameters (the vector's copies call it).
// FUNCTION: STARFLEETOP 0x00552804 ??4tAICharacterParameters@@QAEAAV0@ABV0@@Z

// FUNCTION: STARFLEETOP 0x00552861
tAICharacterParameters::tAICharacterParameters( const tAICharacterParameters & other )
	: tStreamable( other ), field_0xc( other.field_0xc ), field_0x10( other.field_0x10 ), field_0x24( other.field_0x24 ), field_0x28( other.field_0x28 ), field_0x2c( other.field_0x2c ), field_0x50( other.field_0x50 ), field_0x54( other.field_0x54 ), field_0x58( other.field_0x58 ), field_0x59( other.field_0x59 )
{
}

// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
// FUNCTION: STARFLEETOP 0x005528ea
tAICharacterParameters* tAICharacterParameters::scalar_deleting_destructor( unsigned char flags )
{
	this->tAICharacterParameters::~tAICharacterParameters();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00552906
template<> void std::vector<tAICharacterParameters>::reserve( size_type _N )
{
	if( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void *)0 );
		_Ucopy( _First, _Last, _S );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_00552906_use( std::vector<tAICharacterParameters> * parameters, unsigned int n )
{
	parameters->reserve( n );
}

// push_back and the single-value insert below it are specialised in the other order, since push_back calls it.
template<> void std::vector<tAICharacterParameters>::insert( iterator _P, size_type _M, const tAICharacterParameters & _X );

// FUNCTION: STARFLEETOP 0x005529c6
template<> void std::vector<tAICharacterParameters>::push_back( const tAICharacterParameters & _X )
{
	insert( end(), _X );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_005529c6_use( std::vector<tAICharacterParameters> * parameters, const tAICharacterParameters & value )
{
	parameters->push_back( value );
}

// FUNCTION: STARFLEETOP 0x005529d7
template<> void std::vector<tAICharacterParameters>::insert( iterator _P, size_type _M, const tAICharacterParameters & _X )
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

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_005529d7_use( std::vector<tAICharacterParameters> * parameters, const tAICharacterParameters & value )
{
	parameters->insert( parameters->end(), 1, value );
}
