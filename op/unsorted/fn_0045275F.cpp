// Unit:      unsorted/fn_0045275F.cpp
// Functions: 0x0045275f to 0x00452d93, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp
#include <vector>
#include <new>

// HYPOTHESIS: the out-of-line element copy construction 0x00452d93 (the library's _Construct); the
// element type its other caller uses is declared in unsorted/fn_00487F9D.cpp.
struct fn_00487fc1_elem;
void fn_00452d93( fn_00487fc1_elem* dst, const fn_00487fc1_elem& src );

// fn_00452b6f_elem is in unsorted/fn_00452b6f_elem.h; empty lines keep the line numbers.
#include "unsorted/fn_00452b6f_elem.h"






















#include "unsorted/tPoliticalTensionMatrix.h"

// The library's destructor of a vector of 0x20-byte elements with a virtual destructor, which the
// linker shares between vectors: the exe's tPoliticalTensionMatrix destroys its vectors with it.
// HYPOTHESIS: c_0045139e's member c_0045275f (unsorted/c_004280f1.h) is a vector of the element
// above, with the same code.
// MATCH-ONLY: written out as a specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x0045275f
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; it makes the compiler emit the destructor above out of line.
void fn_0045275f_use( std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >* elements )
{
	elements->~vector();
}

#include "unsorted/fn_0045288b_write.h"

// MATCH-ONLY: never called; makes VC6 emit the writer of that header out of line.
#pragma inline_depth( 0 )
void fn_0045288b_use( nDataStore::tOutput& output, const std::vector< tTransporterHoldItem >& value )
{
	nDataStore::operator<<( output, value );
}
#pragma inline_depth()

#include "unsorted/tHexPoint.h"

// MATCH-ONLY: the library's copy with the element's assignment written out, as the original
// expands it in the erase below; tHexPoint::operator= (0x005b69b0) is out of line.
inline tHexPoint* fn_00452794_copy( tHexPoint* first, tHexPoint* last, tHexPoint* dest )
{
	for( ; first != last; ++dest, ++first )
		dest->m_0c = first->m_0c, dest->m_10 = first->m_10;
	return dest;
}

// The library's vector range erase for a tHexPoint.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00452794
template<> std::vector< tHexPoint >::iterator std::vector< tHexPoint >::erase( iterator first, iterator last )
{
	tHexPoint* s = fn_00452794_copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00452794_use( std::vector< tHexPoint >& v )
{
	tHexPoint* (std::vector< tHexPoint >::*range_erase)( tHexPoint*, tHexPoint* ) = &std::vector< tHexPoint >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00452a47_owner
{
public:
	int fn_00452a47(int a1);
	int fn_00452b6f(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tStoresState__tFighterInfo.h"

// Both are written out below (0x0045298d, 0x00452b18).
template<> void std::vector< fn_00452b6f_elem >::reserve( size_type _N );
template<> std::vector< fn_00452b6f_elem >::iterator std::vector< fn_00452b6f_elem >::erase( iterator first, iterator last );
// Written out below (0x00452a58) and in unsorted/fn_00447000.cpp (0x00447f54).
template<> void std::vector< tTransporterHoldItem >::reserve( size_type n );
template<> void std::vector< tTransporterHoldItem >::push_back( const tTransporterHoldItem& _X );

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized as in unsorted/fn_00461000.cpp: the
// original's compiler knew that it cannot throw and set no unwind state for the fighter's base while
// it destroys the fighter's string in the reader below.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

namespace nDataStore
{

// The SDK's stream operator for a vector; tStoresState::tItemRates (0x0045133a) reads its fighters
// with it.
// MATCH-ONLY: the vector's functions in this unit are claimed under other element and owner names,
// so the casts call them by those.
// FUNCTION: STARFLEETOP 0x004527ed
tInput& operator>>( tInput& input, std::vector<tStoresState::tFighterInfo>& value )
{
	std::vector< fn_00452b6f_elem >& elements = *(std::vector< fn_00452b6f_elem >*)&value;
	elements.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	elements.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tStoresState::tFighterInfo type;
		input >> type;
		((fn_00452a47_owner*)&value)->fn_00452a47( (int)&type );
	}

	return input;
}

// The SDK's stream operator for a vector of transporter hold items.
// MATCH-ONLY: the vector's range erase is the copy claimed for tHexPoint (0x00452794), an element
// with the same layout, so the cast calls it by that name.
// FUNCTION: STARFLEETOP 0x004528e4
template<> tInput& operator>>( tInput& input, std::vector< tTransporterHoldItem >& value )
{
	((std::vector< tHexPoint >*)&value)->clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tTransporterHoldItem type( 0, 0 );
		input >> type;
		value.push_back( type );
	}

	return input;
}

}

// The library's vector::reserve for this element.
// FUNCTION: STARFLEETOP 0x0045298d
template<> void std::vector< fn_00452b6f_elem >::reserve( size_type _N )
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

// MATCH-ONLY: never called; it makes the compiler emit the reserve above out of line.
void fn_0045298d_use( std::vector< fn_00452b6f_elem >* elements )
{
	elements->reserve( 1 );
}

// FUNCTION: STARFLEETOP 0x00452a47
int fn_00452a47_owner::fn_00452a47(int a1)
{
	return fn_00452b6f(m_8, 1, a1);
}

#include <vector>
#include "unsorted/tTransporterHoldItem.h"
#include "unsorted/tStoresState__tFighterInfo.h"

// The element copy construction 0x004282c7, held out of line in unsorted/tTransporterHoldItem.cpp.
namespace std
{
template<> void _Construct( tTransporterHoldItem* _P, const tTransporterHoldItem& _V );
};

// MATCH-ONLY: the library's reserve for this element, written out as a specialization so that
// the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00452a58
template<> void std::vector< tTransporterHoldItem >::reserve( size_type n )
{
	if( ( _First == 0 ? 0 : _End - _First ) < n )
	{
		int count = n;
		if( count < 0 )
			count = 0;
		tTransporterHoldItem* s = (tTransporterHoldItem*)operator new( count * sizeof( tTransporterHoldItem ) );
		_Ucopy( _First, _Last, s );
		_Destroy( _First, _Last );
		operator delete( _First );
		_End = s + n;
		int size = ( _First == 0 ? 0 : _Last - _First );
		_First = s;
		_Last = s + size;
	}
}

// MATCH-ONLY: never called; it makes the compiler emit the reserve above out of line.
void fn_00452a58_use( std::vector< tTransporterHoldItem >* elements )
{
	elements->reserve( 1 );
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00452b18
template<> std::vector< fn_00452b6f_elem >::iterator std::vector< fn_00452b6f_elem >::erase( iterator first, iterator last )
{
	fn_00452b6f_elem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00452b18_use( std::vector< fn_00452b6f_elem >& v )
{
	fn_00452b6f_elem* (std::vector< fn_00452b6f_elem >::*range_erase)( fn_00452b6f_elem*, fn_00452b6f_elem* ) = &std::vector< fn_00452b6f_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00452b6f
template<> void std::vector< fn_00452b6f_elem >::insert( iterator _P, size_type _M, const fn_00452b6f_elem& _X )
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

// MATCH-ONLY: never called; it makes the compiler emit the insert above out of line.
void fn_00452b6f_use( std::vector< fn_00452b6f_elem >* elements, const fn_00452b6f_elem& value )
{
	elements->insert( elements->end(), 1, value );
}

// HYPOTHESIS: the element is a tStoresState::tFighterInfo, by the copy constructor called.
// FUNCTION: STARFLEETOP 0x00452d93
void fn_00452d93( fn_00487fc1_elem* dst, const fn_00487fc1_elem& src )
{
	new ((void*)dst) tStoresState::tFighterInfo( *(const tStoresState::tFighterInfo*)&src );
}
