// Unit:      unsorted/fn_00627A80.cpp
// Functions: 0x00627a80 to 0x00627f00, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <memory>
#include "Tiger/tstring.h"
#include "unsorted/fn_00678ea0_tree.h"
#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/fn_00558136_tree.h"

// HYPOTHESIS: the value node of a map keyed by tString with a four-byte mapped value, likely
// std::pair<const tString, int>. A stand-in class, as that pair's _Construct already names the copy
// at 0x0067c4d0.
struct fn_00627f00_value
{
	tString	first;
	int		second;
};

// MATCH-ONLY: the library's members that the original calls out of line, declared as specializations,
// so that VC6 calls them and emits no copy of them.
namespace std
{
template<> void _Construct( fn_00627f00_value* _P, const fn_00627f00_value& _V );	// 0x00627f00
}
template<> fn_006373b0_tree::_Nodeptr fn_006373b0_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x006373b0
template<> fn_006373b0_tree::iterator fn_006373b0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00627cb0
template<> void fn_00684120_tree::iterator::_Dec();	// 0x006847e0

// MATCH-ONLY: the library's _Insert, which the original expands once in 0x00627a80 and calls
// (0x00627cb0) elsewhere in it. The rotations are the bodies every tree shares (0x00556fd0,
// 0x00558526), and those and _Construct (0x00627f00) are called by the names they are claimed under.
struct fn_00627a80_access : public fn_006373b0_tree
{
	void	rotateLeft( _Nodeptr _X ) { ( (fn_00556ae8_tree*)this )->fn_00556fd0( (fn_00556ae8_tree::node*)_X ); }
	void	rotateRight( _Nodeptr _X ) { ( (fn_00558136_tree*)this )->fn_00558526( (fn_00558136_tree::node*)_X ); }
	iterator	insertNode( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
	{
		_Nodeptr _Z = _Buynode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( (fn_00627f00_value*)&_Value( _Z ), *(const fn_00627f00_value*)&_V );
		++_Size;
		if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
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
						rotateLeft( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateRight( _Parent( _Parent( _X ) ) );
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
						rotateRight( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					rotateLeft( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return ( iterator( _Z ) );
	}
};

// The library's insert of the map of ints by name, with the first _Insert expanded.
// MATCH-ONLY: written as a specialization, so that the members the original shares between its trees
// are called by the names their addresses have.
// HYPOTHESIS: 99.98%; every byte agrees and only the name of the _Construct at 0x00627f00 differs. The
// symbol table names it as that of std::pair<const tString, int>; it is claimed on a stand-in below.
// FUNCTION: STARFLEETOP 0x00627a80
template<> fn_006373b0_tree::_Pairib fn_006373b0_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( ( (fn_00627a80_access*)this )->insertNode( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		( (fn_00684120_tree::iterator&)_P )._Dec();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// The library's _Insert of the same map, with _Buynode and the rotations expanded.
// MATCH-ONLY: _Buynode is written out, as the out-of-line copy (0x006373b0) is declared above.
// HYPOTHESIS: 99.98%; every byte agrees and only the name of the _Construct at 0x00627f00 differs, as
// in 0x00627a80 above.
// FUNCTION: STARFLEETOP 0x00627cb0
template<> fn_006373b0_tree::iterator fn_006373b0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _Z ) = _Y;
	_Color( _Z ) = _Red;
	_Isnil( _Z ) = false;
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	std::_Construct( (fn_00627f00_value*)&_Value( _Z ), *(const fn_00627f00_value*)&_V );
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

namespace std
{
// FUNCTION: STARFLEETOP 0x00627f00
template<> void _Construct( fn_00627f00_value* _P, const fn_00627f00_value& _V )
{
	new ( (void*)_P ) fn_00627f00_value( _V );
}
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the insert above. Not a function of
// the original.
#pragma inline_depth( 0 )
void fn_emit_00627a80( fn_006373b0_tree* tree, const fn_006373b0_tree::value_type& value )
{
	tree->insert( value );
}
#pragma inline_depth()
