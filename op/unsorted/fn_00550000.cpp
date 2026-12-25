// Unit:      unsorted/fn_00550000.cpp
// Functions: 0x00550092 to 0x005503ac, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is called out of line (0x00428313)
#include <vector>
#include <new>
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"

#include "unsorted/tStoresState.h"

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw() as in
// unsorted/fn_00461000.cpp: the original keeps no unwind state for the selection's name while
// 0x00550150 destroys it.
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

// HYPOTHESIS: a 0x20-byte element of the vector copied below; its real type is not known.
struct fn_00550092_elem
{
	char	pad00[0x20];
};

// HYPOTHESIS: the out-of-line element copy construction 0x005501ee (the library's _Construct).
void fn_005501ee( fn_00550092_elem* dst, const fn_00550092_elem& src );

// MATCH-ONLY: the library's copy constructor of std::vector< fn_00550092_elem > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00550092
template<>
std::vector< fn_00550092_elem >::vector( const std::vector< fn_00550092_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_00550092_elem* last = x._Last;
	fn_00550092_elem* src = x._First;
	fn_00550092_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		fn_005501ee( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< fn_00550092_elem > fn_00550092_use( const std::vector< fn_00550092_elem >& x )
{
	return x;
}

// HYPOTHESIS: the vector write that tStoresState__tItemRates.cpp names for vector< tFighterInfo >; its
// elements are 0x20 bytes, so this unit's 0x20-byte element stands in, each written as a streamable.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x005500fa
tOutput& operator<<( tOutput& output, const std::vector<tStoresState::tFighterInfo>& value )
{
	const std::vector< fn_00550092_elem >& elements = *(const std::vector< fn_00550092_elem >*)&value;
	int32u size = elements.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< fn_00550092_elem >::const_iterator i = elements.begin();
		 i != elements.end();
		 i++ )
	{
		output << *(const tStreamable*)i;
	}

	return output;
}

}

#include "unsorted/fn_005505f1_Record.h"

// HYPOTHESIS: the element of the vector below: 0x20 bytes with a virtual destructor first in its
// vtable, as the insert below strides and destroys; its real type is not known. It is likely
// fn_00550092_elem, whose copy construction it shares.
struct fn_005503ac_elem
{
	virtual ~fn_005503ac_elem();
	// MATCH-ONLY: the original assigns the element through 0x005505f1, which the casts name.
	fn_005503ac_elem& operator=( const fn_005503ac_elem& other )
	{
		((fn_005505f1_Record*)this)->fn_005505f1( (const fn_005505f1_Record*)&other );
		return *this;
	}

	char	pad04[0x1c];
};

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x005501ee as this element's _Construct.
template<> inline void _Construct( fn_005503ac_elem* _P, const fn_005503ac_elem& _V )
{
	fn_005501ee( (fn_00550092_elem*)_P, *(const fn_00550092_elem*)&_V );
}
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00550344_owner
{
public:
	int fn_00550344(int a1);
	int fn_005503ac(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// The vector members the stream operator uses are only declared, so that they are called.
template<> void std::vector< fn_005503ac_elem >::reserve( size_type _N );
template<> std::vector< fn_005503ac_elem >::iterator std::vector< fn_005503ac_elem >::erase( iterator _F, iterator _L );

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the vector's
// members are called on the element type that their claims below name.
// FUNCTION: STARFLEETOP 0x00550150
template<> tInput& operator>>( tInput& input, std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection >& value )
{
	std::vector< fn_005503ac_elem >& elements = *(std::vector< fn_005503ac_elem >*)&value;
	elements.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	elements.reserve( size );

	for( int32u i = 0; i < size; i++ )
	{
		nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_00550344_owner*)&value)->fn_00550344( (int)&type );
	}

	return input;
}

}

// HYPOTHESIS: the element is a tChooseMissionRequest::tMissionSelection, whose copy it makes.
// FUNCTION: STARFLEETOP 0x005501ee
void fn_005501ee( fn_00550092_elem* dst, const fn_00550092_elem& src )
{
	new( (void*)dst ) nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection(
		*(const nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection*)&src );
}

// The library's vector::reserve for this element.
// FUNCTION: STARFLEETOP 0x0055028a
template<> void std::vector< fn_005503ac_elem >::reserve( size_type _N )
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
void fn_0055028a_use( std::vector< fn_005503ac_elem >* elements )
{
	elements->reserve( 1 );
}

// FUNCTION: STARFLEETOP 0x00550344
int fn_00550344_owner::fn_00550344(int a1)
{
	return fn_005503ac(m_8, 1, a1);
}

// The library's vector::erase( first, last ) for this element.
// FUNCTION: STARFLEETOP 0x00550355
template<> std::vector< fn_005503ac_elem >::iterator std::vector< fn_005503ac_elem >::erase( iterator _F, iterator _L )
{
	iterator _S = std::copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return _F;
}

// MATCH-ONLY: never called; it makes the compiler emit the erase above out of line.
void fn_00550355_use( std::vector< fn_005503ac_elem >* elements )
{
	elements->clear();
}

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005503ac
template<> void std::vector< fn_005503ac_elem >::insert( iterator _P, size_type _M, const fn_005503ac_elem& _X )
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
void fn_005503ac_use( std::vector< fn_005503ac_elem >* elements, const fn_005503ac_elem& value )
{
	elements->insert( elements->end(), 1, value );
}
