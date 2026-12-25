//	fn_005a1b95_insert.h: the insert (0x005a1b95) and the node insert (0x005a1fac) of the map of ships.

#ifndef fn_005a1b95_insert_h
#define fn_005a1b95_insert_h 1

#include <functional>
#include <map>

#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/fn_005a211e_Iterator.h"
#include "unsorted/tShip.h"

// The construct helper of the tree's value is defined in unsorted/fn_005A2000.cpp.
struct fn_005a2162_value;
void fn_005a2162( fn_005a2162_value *p, const fn_005a2162_value &v );

typedef std::map<long, tShip>::_Imp fn_005a1a83_tree;

// MATCH-ONLY: the library's node insert, written as a specialization so every unit's copy is
// this one; the casts call the value's construct helper under the name 0x005a2162 is claimed with.
// 0x00556fd0 and 0x00558526 are the rotations, called by their claimed names.
// FUNCTION: STARFLEETOP 0x005a1fac
template<> inline fn_005a1a83_tree::iterator fn_005a1a83_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	fn_005a2162( (fn_005a2162_value*)&_Value( _Z ), (const fn_005a2162_value&)_V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || ( (const std::greater<long>&)key_compare )( _Kfn()( _V ), _Key( _Y ) ) )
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
					( (fn_00556ae8_tree*)this )->fn_00556fd0( (fn_00556ae8_tree::node*)_X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				( (fn_00556ae8_tree*)this )->fn_00558526( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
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
					( (fn_00556ae8_tree*)this )->fn_00558526( (fn_00556ae8_tree::node*)_X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				( (fn_00556ae8_tree*)this )->fn_00556fd0( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// MATCH-ONLY: the library's insert, written as a specialization so every unit's copy is this
// one; the cast calls the iterator's decrement under the name 0x005a211e is claimed with.
// HYPOTHESIS: the original's map orders its keys with std::greater<long>, as this insert and the
// node insert 0x005a1fac compare them; the casts of key_compare keep the tree's claimed names.
// FUNCTION: STARFLEETOP 0x005a1b95
template<> inline fn_005a1a83_tree::_Pairib fn_005a1a83_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = ( (const std::greater<long>&)key_compare )( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		( (fn_005a211e_Iterator&)_P ).fn_005a211e();
	if ( ( (const std::greater<long>&)key_compare )( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

#endif
