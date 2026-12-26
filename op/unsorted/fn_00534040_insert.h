//	fn_00534040_insert.h: the tree _Insert of the map from a character to a string.
// Evidence:  0x00534040 (calls; original name and file unknown).

#ifndef fn_00534040_insert_h
#define fn_00534040_insert_h 1

#include "unsorted/fn_00533e61_tree.h"
#include "unsorted/fn_005f3dfb_tree.h"

struct fn_0052ace1_elem;
void fn_0052abbf(fn_0052ace1_elem* _P, const fn_0052ace1_elem& _V);

// The game's out-of-line copy of the library's tree _Insert, for the tree of 0x00533e61.
// HYPOTHESIS: 0x0052abbf is the value's _Construct, 0x00556fd0 and 0x00558526 the rotations.
// MATCH-ONLY: written as an inline specialization so that every unit that emits it compiles the
// same copy (fn_00533000.cpp emits it although it is declared as defined elsewhere); the rotations are
// called on fn_005f3dfb_tree, which declares them by the names their addresses have.
// FUNCTION: STARFLEETOP 0x00534040
template<> inline fn_00533e61_tree::iterator fn_00533e61_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V )
{
	// MATCH-ONLY: the original's library built the node itself: colour byte at +0x20, nil flag at
	// +0x21, a per-instance nil node at +0x8 and the size at +0x10.
	_Nodeptr _Z = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	*( (char*)_Z + 0x20 ) = 0;
	*( (char*)_Z + 0x21 ) = 0;
	_Parent( _Z ) = _Y;
	_Left( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	_Right( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	fn_0052abbf( (fn_0052ace1_elem*)&_Value( _Z ), (const fn_0052ace1_elem&)_V );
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
					((fn_005f3dfb_tree*)this)->fn_00556fd0( (fn_005f3dfb_node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x20 ) = 0;
				((fn_005f3dfb_tree*)this)->fn_00558526( (fn_005f3dfb_node*)_Parent( _Parent( _X ) ) );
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
					((fn_005f3dfb_tree*)this)->fn_00558526( (fn_005f3dfb_node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x20 ) = 0;
				((fn_005f3dfb_tree*)this)->fn_00556fd0( (fn_005f3dfb_node*)_Parent( _Parent( _X ) ) );
			}
		}
	*( (char*)_Root() + 0x20 ) = 1;
	return ( iterator( _Z ) );
}

#endif	// fn_00534040_insert_h
