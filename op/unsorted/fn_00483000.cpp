// Unit:      unsorted/fn_00483000.cpp
// Functions: 0x0048301f to 0x00483dd4, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <set>
#include <vector>
#include "unsorted/tShip.h"
#include <map>
#include "Tiger/tstring.h"
#include "unsorted/tActionBase.h"
#include "unsorted/fn_004832b3_elem.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/tSkirmConnector.h"
#include "unsorted/fn_004D3143.h"

long fn_004d33a8( long arg1, long arg2 );

// HYPOTHESIS: shows a team's three ship names and presence flags in its controls.
// FUNCTION: STARFLEETOP 0x00483190
void tSkirmConnector::fn_00483190( int team )
{
	for (int slot = 0; slot < 3; slot++)
	{
		field_e8[slot] = field_1c0[team * 3 + slot];
		fn_004d33a8( 0x1000c + slot, field_520[team * 3 + slot] );
	}
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004832a6_owner
{
public:
	void fn_004832a6(char a1);

	char	pad00[0x1944];
	char	m_1944;
};

// FUNCTION: STARFLEETOP 0x004832a6
void fn_004832a6_owner::fn_004832a6(char a1)
{
	m_1944 = a1;
}

// FUNCTION: STARFLEETOP 0x004832b3
template<> std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

template class std::set<fn_004832b3_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line

// FUNCTION: STARFLEETOP 0x004832eb
template<> tEventAction * & std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::operator[]( const tString & _Kv )
{
	iterator _P = insert( value_type( _Kv, (tEventAction *)0 ) ).first;
	return ( *_P ).second;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
tEventAction * fn_004832eb_use( std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > > * actions, const tString & name )
{
	return ( *actions )[ name ];
}

// FUNCTION: STARFLEETOP 0x0048333e
template<> std::vector<tShip>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
void fn_0048333e_use( std::vector<tShip> * ships )
{
	ships->~vector();
}

#include "unsorted/fn_00483376_owner.h"
// The class is in the header above; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x00483376
int fn_00483376_owner::fn_00483376(int a1)
{
	return fn_0048350d(m_8, 1, a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
#include "unsorted/fn_00483387_owner.h"
//
//
//
//
//
//
//
//

// FUNCTION: STARFLEETOP 0x00483387
int fn_00483387_owner::fn_00483387(int a1)
{
	return fn_00483784(m_8, 1, a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00483398_owner
{
public:
	int fn_00483398(int a1);
	int fn_004839ba(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00483398
int fn_00483398_owner::fn_00483398(int a1)
{
	return fn_004839ba(m_8, 1, a1);
}

#include "unsorted/fn_0048350d_Elem.h"

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fd7e.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004833a9
template<>
std::vector< fn_0048350d_Elem >::iterator std::vector< fn_0048350d_Elem >::erase( iterator first, iterator last )
{
	fn_0048350d_Elem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_004833a9_use( std::vector< fn_0048350d_Elem >& v )
{
	fn_0048350d_Elem* (std::vector< fn_0048350d_Elem >::*range_erase)( fn_0048350d_Elem*, fn_0048350d_Elem* ) = &std::vector< fn_0048350d_Elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0048340c
template<>
std::vector< tPlayingTeamInfo >::iterator std::vector< tPlayingTeamInfo >::erase( iterator first, iterator last )
{
	tPlayingTeamInfo *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0048340c_use( std::vector< tPlayingTeamInfo >& v )
{
	tPlayingTeamInfo* (std::vector< tPlayingTeamInfo >::*range_erase)( tPlayingTeamInfo*, tPlayingTeamInfo* ) = &std::vector< tPlayingTeamInfo >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// Defined at the end of this unit (0x00483d5f).
template<> void std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::iterator::_Dec();

// Defined at the end of this unit (0x00483c15).
template<> std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::iterator std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type & _V );

// The library's tree insert (<xtree>) for the map above.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00483463
template<> std::pair< std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::iterator, bool > std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::insert( const value_type & _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X); }
	if (_Multi)
		return (_Pairib(_Insert(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(_Insert(_X, _Y, _V), true));
	else
		--_P;
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(_Insert(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}











// The library's vector::insert( iterator, size_type, const T& ) for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0048350d
template<> void std::vector< fn_0048350d_Elem >::insert( iterator _P, size_type _M, const fn_0048350d_Elem& _X )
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

// MATCH-ONLY: never called; the specialization of 0x0048350d is inline, and this makes VC6 emit it.
void fn_0048350d_use( std::vector< fn_0048350d_Elem >* v, const fn_0048350d_Elem& value )
{
	void (std::vector< fn_0048350d_Elem >::*insert)( fn_0048350d_Elem*, unsigned int, const fn_0048350d_Elem& ) = &std::vector< fn_0048350d_Elem >::insert;
	(v->*insert)( v->end(), 1, value );
}

// MATCH-ONLY: declared only, so that the library's _Construct stays a call.
namespace std { template<> void _Construct( tPlayingTeamInfo* _P, const tPlayingTeamInfo& _V ); }

// The library's vector::insert( iterator, size_type, const T& ) for tPlayingTeamInfo.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00483784
template<> void std::vector< tPlayingTeamInfo >::insert( iterator _P, size_type _M, const tPlayingTeamInfo& _X )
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

// MATCH-ONLY: never called; the specialization of 0x00483784 is inline, and this makes VC6 emit it.
void fn_00483784_use( std::vector< tPlayingTeamInfo >* v, const tPlayingTeamInfo& value )
{
	void (std::vector< tPlayingTeamInfo >::*insert)( tPlayingTeamInfo*, unsigned int, const tPlayingTeamInfo& ) = &std::vector< tPlayingTeamInfo >::insert;
	(v->*insert)( v->end(), 1, value );
}

// The library's tree _Insert (<xtree>) for that map.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00483c15
template<> std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::iterator std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type & _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	_Consval( &_Value( _Z ), _V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// The library's tree iterator decrement (<xtree>) for that map, which insert above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00483d5f
template<> void std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::iterator::_Dec()
{
	if ( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if ( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

// HYPOTHESIS: the library's std::_Construct for that map's value, held out of line.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std {
// FUNCTION: STARFLEETOP 0x00483d9a
template<> inline void _Construct( std::pair<const tString, tEventAction * >* _P, const std::pair<const tString, tEventAction * >& _V )
{
	new ((void*)_P) std::pair<const tString, tEventAction * >( _V );
} }

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void (*fn_00483d9a_use)( std::pair<const tString, tEventAction * >*, const std::pair<const tString, tEventAction * >& ) = &std::_Construct;
