//	fn_0060b19d_insert.h: the node insert of std::map<int, long>.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0060b19d_insert_h
#define fn_0060b19d_insert_h 1

#include <map>

#include "unsorted/fn_00556ae8_tree.h"

#include <new>

void fn_005bd317( void* dest, const void* src );

// The node insert of the map of long by int (its insert is 0x0057f946).
// MATCH-ONLY: written as a specialization; it is emitted by unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
// MATCH-ONLY: the rotations are the bodies every tree shares (0x00556fd0, 0x00558526), called by the
// names they are claimed under.
// FUNCTION: STARFLEETOP 0x0060b19d
template<> inline std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::iterator std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V )
{
	// MATCH-ONLY: the original's library built the node itself: colour byte at +0x14, nil flag at
	// +0x15, a per-instance nil node at +0x8 and the size at +0x10.
	_Nodeptr _Z = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	*( (char*)_Z + 0x14 ) = 0;
	*( (char*)_Z + 0x15 ) = 0;
	_Parent( _Z ) = _Y;
	_Left( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	_Right( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	fn_005bd317( &_Value( _Z ), &_V );
	++*(size_type*)( (char*)this + 0x10 );
	if ( _Y == _Head || _X != *(_Nodeptr*)( (char*)this + 8 ) || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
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
	for ( _X = _Z; _X != _Root() && *( (char*)_Parent( _X ) + 0x14 ) == 0; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x14 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Y + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x14 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Y + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x14 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x14 ) = 0;
				((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
	*( (char*)_Root() + 0x14 ) = 1;
	return ( iterator( _Z ) );
}

#endif // fn_0060b19d_insert_h
