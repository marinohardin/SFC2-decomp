//	fn_0059ed42_elem.h: the element of the vector at tMissionComplete's field_214.

#if !defined( fn_0059ed42_elem_h )
#define fn_0059ed42_elem_h

#include "Common/Database/DatabaseID.h"
#include "Common/DateAndTime.h"
#include "unsorted/fn_00485d3d_value.h"
#include <algorithm>
#include <utility>
#include <vector>

// HYPOTHESIS: the element of tMissionComplete's field_214: a character and the medal it is awarded.
struct fn_0059ed42_elem
{
	fn_0059ed42_elem( const nDatabase::tID& id, int32 medal ) : m_00( id ), m_10( medal ) {}

	nDatabase::tID m_00;
	int32 m_10;
};

// HYPOTHESIS: a 0x14-byte element, a streamable of tDateAndTime's layout and a word. The first
// part may be another class whose assignment the linker folded into tDateAndTime's.
struct fn_0059f326_elem
{
	tDateAndTime	m_00;
	int		m_10;
};
typedef std::vector< fn_0059f326_elem > fn_0059f326_vector;

// MATCH-ONLY: the library's _Construct and _Destroy for this element, sent to the names the tree
// gives their out-of-line copies (0x0059f5cb and the destructor 0x00485d3d).
namespace nDatabase { class tDatabaseObject; }
typedef std::pair<const nDatabase::tID, nDatabase::tDatabaseObject*> fn_0059f5cb_pair;
namespace std
{
void _Construct( fn_0059f5cb_pair* _P, const fn_0059f5cb_pair& _V );

template<> inline void _Construct( fn_0059f326_elem* _P, const fn_0059f326_elem& _V )
{
	_Construct( (fn_0059f5cb_pair*)_P, (const fn_0059f5cb_pair&)_V );
}

template<> inline void _Destroy( fn_0059f326_elem* _P )
{
	((fn_00485d3d_value*)_P)->~fn_00485d3d_value();
}
};

// The library's vector::insert( iterator, size_type, const T& ) for the 0x14-byte element.
// MATCH-ONLY: written as a specialization so every unit's copy is this one.
// FUNCTION: STARFLEETOP 0x0059f326
template<> inline void fn_0059f326_vector::insert( iterator _P, size_type _M, const fn_0059f326_elem& _X )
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

// MATCH-ONLY: the library's one-element insert of the vector of fn_0059ed42_elem, written out here so
// that every unit's copy calls the insert 0x0059f326 under the name it is claimed with.
// FUNCTION: STARFLEETOP 0x0059f0c0
template<>
inline std::vector< fn_0059ed42_elem >::iterator std::vector< fn_0059ed42_elem >::insert( iterator _P, const fn_0059ed42_elem& _X )
{
	size_type _O = _P - begin();
	( (fn_0059f326_vector*)this )->insert( (fn_0059f326_elem*)_P, 1, (const fn_0059f326_elem&)_X );
	return (begin() + _O);
}

#endif
