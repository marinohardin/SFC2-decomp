// Unit:      unsorted/fn_00534000.cpp
// Functions: 0x00534040 to 0x00534040, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00533e61_tree.h"
#include "unsorted/fn_005f3dfb_tree.h"

struct fn_0052ace1_elem;
void fn_0052abbf(fn_0052ace1_elem* _P, const fn_0052ace1_elem& _V);

// The game's out-of-line copy of the library's tree _Insert, for the tree of 0x00533e61.
// HYPOTHESIS: 0x0052abbf is the value's _Construct, 0x00556fd0 and 0x00558526 the rotations.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the rotations are
// called on fn_005f3dfb_tree, which declares them by the names their addresses have.
// FUNCTION: STARFLEETOP 0x00534040
template<> fn_00533e61_tree::iterator fn_00533e61_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V )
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

// MATCH-ONLY: never read; the address taken makes VC6 emit the member above out of line. The class
// is only there to reach the protected member.
struct fn_00534040_use : public fn_00533e61_tree
{
	typedef iterator (fn_00533e61_tree::*tInsert)( _Nodeptr, _Nodeptr, const value_type& );
	static tInsert g_fn_00534040;
};
fn_00534040_use::tInsert fn_00534040_use::g_fn_00534040 = &fn_00534040_use::_Insert;
