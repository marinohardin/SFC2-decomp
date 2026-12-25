//	fn_00483c15_insert.h: the tree _Insert of std::map< tString, tEventAction* > (0x00483c15).
// Evidence:  library (STL)

#ifndef fn_00483c15_insert_h
#define fn_00483c15_insert_h 1

#include <map>
#include "Tiger/tstring.h"
#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/tActionBase.h"

// The library's tree _Insert (<xtree>) for that map.
// MATCH-ONLY: written as a specialization inline and shared, so that every unit's copy is this one.
// MATCH-ONLY: the rotations are the bodies every tree shares (0x00556fd0, 0x00558526), called by the
// names they are claimed under.
// FUNCTION: STARFLEETOP 0x00483c15
template<> inline std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::iterator std::_Tree< tString, std::pair<const tString, tEventAction * >, std::map< tString, tEventAction *, std::less< tString >, std::allocator< tEventAction * > >::_Kfn, std::less< tString >, std::allocator< tEventAction * > >::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type & _V )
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
					((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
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
					((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

#endif // fn_00483c15_insert_h
