//	fn_0058f576_insert.h: the node insert of the map of wrapped objects by a number.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0058f576_insert_h
#define fn_0058f576_insert_h 1

#include <map>

#include "unsorted/fn_00556ae8_tree.h"
#include "Common/Thread/SingleAccessWrapper.h"

// HYPOTHESIS: tObject_005391b0 is declared only inside unsorted/tClientCharacter.cpp; it is
// forward-declared here rather than declared a second time.
class tObject_005391b0; template<> void tSingleAccessWrapper<tObject_005391b0>::Delete();	// defined in unsorted/fn_005FF000.cpp

// Both are defined in unsorted/fn_0058F000.cpp (0x0058f6ba, 0x0058f829).
template<> tSingleAccessWrapper<tObject_005391b0>::tSingleAccessWrapper( const tSingleAccessWrapper<tObject_005391b0>& copy );
template<> bool tSingleAccessWrapper<tObject_005391b0>::IsValid() const;

// The construct helper is defined in unsorted/fn_0058F000.cpp.
void fn_0058f7f1( std::pair<const int, tSingleAccessWrapper<tObject_005391b0> > *p, const std::pair<const int, tSingleAccessWrapper<tObject_005391b0> > &v );

// MATCH-ONLY: written as a specialization; it is emitted by unsorted/fn_0058F000.cpp.
// MATCH-ONLY: the rotations are the bodies every tree shares (0x00556fd0, 0x00558526), called by the
// names they are claimed under.
// FUNCTION: STARFLEETOP 0x0058f576
template<> inline std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::iterator std::_Tree< int, std::pair<const int, tSingleAccessWrapper<tObject_005391b0> >, std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Kfn, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > >::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V )
{
	// MATCH-ONLY: the original's library built the node itself: colour byte at +0x28, nil flag at
	// +0x29, a per-instance nil node at +0x8 and the size at +0x10.
	_Nodeptr _Z = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	*( (char*)_Z + 0x28 ) = 0;
	*( (char*)_Z + 0x29 ) = 0;
	_Parent( _Z ) = _Y;
	_Left( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	_Right( _Z ) = *(_Nodeptr*)( (char*)this + 8 );
	fn_0058f7f1( &_Value( _Z ), _V );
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
	for ( _X = _Z; _X != _Root() && *( (char*)_Parent( _X ) + 0x28 ) == 0; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x28 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Y + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( *( (char*)_Y + 0x28 ) == 0 )
			{
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Y + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					((fn_00556ae8_tree*)this)->fn_00558526( (fn_00556ae8_tree::node*)_X );
				}
				*( (char*)_Parent( _X ) + 0x28 ) = 1;
				*( (char*)_Parent( _Parent( _X ) ) + 0x28 ) = 0;
				((fn_00556ae8_tree*)this)->fn_00556fd0( (fn_00556ae8_tree::node*)_Parent( _Parent( _X ) ) );
			}
		}
	*( (char*)_Root() + 0x28 ) = 1;
	return ( iterator( _Z ) );
}

#endif // fn_0058f576_insert_h
