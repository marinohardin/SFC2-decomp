//	fn_005fb71d_insert.h: the tree _Insert of std::map<std::string, int> (0x005fb71d).
// Evidence:  library (STL)

#ifndef fn_005fb71d_insert_h
#define fn_005fb71d_insert_h 1

#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/fn_005fb14e_tree.h"

// The game's out-of-line copy of the library's tree _Insert, for the tree keyed by a string.
// HYPOTHESIS: the tree is the one of 0x005fb2cd; 0x005fba9d is the value's copy constructor,
// 0x00556fd0 and 0x00558526 the rotations.
// MATCH-ONLY: written as a specialization inline and shared, so that every unit's copy is this one, as for 0x005fb00a.
// MATCH-ONLY: the rotations are the bodies every tree shares (0x00556fd0, 0x00558526), called by the
// names they are claimed under.
// FUNCTION: STARFLEETOP 0x005fb71d
template<> inline std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::iterator std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V )
{
	// MATCH-ONLY: the original's library built the node itself: colour byte at +0x20, nil flag at
	// +0x21, a per-instance nil node at +0x8 and the size at +0x10.
	_Nodeptr _Z = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	*( (char*)_Z + 0x20 ) = 0;
	*( (char*)_Z + 0x21 ) = 0;
	_Parent( _Z ) = _Y;
	_Left( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	_Right( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	_Consval( &_Value( _Z ), _V );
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
	for ( _X = _Z; _X != _Root() && *( (char*)_Parent( _X ) + 0x20 ) == 0; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x20 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Y + 0x20 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x20 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x20 ) = 0;
				((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x20 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Y + 0x20 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x20 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x20 ) = 0;
				((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
	*( (char*)_Root() + 0x20 ) = 1;
	return ( iterator( _Z ) );
}

#endif // fn_005fb71d_insert_h
