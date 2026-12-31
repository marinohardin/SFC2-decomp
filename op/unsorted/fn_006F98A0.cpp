// Unit:      unsorted/fn_006F98A0.cpp
// Functions: 0x006f98a0 to 0x006f9f40, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <utility>
#include "Common/DataStore/Streamable.h"

typedef nDataStore::tStreamable::iObjectIDInfoLookup::_Imp fn_006f9ef0_tree;

// MATCH-ONLY: the library's members that the original calls out of line, declared as specializations,
// so that VC6 calls them (it still emits copies of those with a body in <xtree>). The original
// shares the two rotations between its trees, under the name of the tree of a map of chars to longs.
typedef std::map<char, long>::_Imp fn_00613b70_tree;
template<> void fn_00613b70_tree::_Lrotate( _Nodeptr _X );	// 0x00613b70
template<> void fn_00613b70_tree::_Rrotate( _Nodeptr _X );	// 0x006d3d60
template<> fn_006f9ef0_tree::_Nodeptr fn_006f9ef0_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x006fa190
template<> fn_006f9ef0_tree::iterator fn_006f9ef0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x006f9f40
template<> void fn_006f9ef0_tree::iterator::_Dec();	// 0x006e01c0
namespace std
{
template<> void _Construct( pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>* _P, const pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>& _V );	// 0x006fa1b0
}

// MATCH-ONLY: the rotations are protected, hence the class.
class fn_006f98a0_shared : public fn_00613b70_tree
{
public:
	void	lrotate( void* node ) { _Lrotate( (_Nodeptr)node ); }
	void	rrotate( void* node ) { _Rrotate( (_Nodeptr)node ); }
};

// MATCH-ONLY: calls the two members for the insert below. Called from the tree itself, VC6 takes the
// library's inline bodies and expands them; from a derived class it calls the specializations.
class fn_006f98a0_open : public fn_006f9ef0_tree
{
public:
	__forceinline void*	buynode( void* parent, char color ) { return _Buynode( (_Nodeptr)parent, color ); }
	__forceinline const iterator&	insertAt( void* x, void* y, const value_type& v ) { return (const iterator&)_Insert( (_Nodeptr)x, (_Nodeptr)y, v ); }
};

// The library's insert of one value (<xtree>).
// MATCH-ONLY: _Insert is written out for the multi flag, where the original has it expanded; the
// other two steps call it.
// FUNCTION: STARFLEETOP 0x006f98a0
template<> fn_006f9ef0_tree::_Pairib fn_006f9ef0_tree::insert( const value_type& _V )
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
	{
		_Nodeptr _Z = (_Nodeptr)( (fn_006f98a0_open *)this )->buynode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( &_Value( _Z ), _V );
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
						( (fn_006f98a0_shared *)this )->lrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_006f98a0_shared *)this )->rrotate( _Parent( _Parent( _X ) ) );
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
						( (fn_006f98a0_shared *)this )->rrotate( _X );
					}
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Parent( _Parent( _X ) ) ) = _Red;
					( (fn_006f98a0_shared *)this )->lrotate( _Parent( _Parent( _X ) ) );
				}
			}
		_Color( _Root() ) = _Black;
		return _Pairib( iterator( _Z ), true );
	}
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return _Pairib( ( (fn_006f98a0_open *)this )->insertAt( _X, _Y, _V ), true );
	else
		--_P;
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return _Pairib( ( (fn_006f98a0_open *)this )->insertAt( _X, _Y, _V ), true );
	return _Pairib( _P, false );
}

// MATCH-ONLY: never called; makes VC6 emit the insert above, which the library defines inline.
#pragma inline_depth(0)
void fn_emit_006f98a0( fn_006f9ef0_tree* tree, const fn_006f9ef0_tree::value_type& value )
{
	tree->insert( value );
}
#pragma inline_depth()

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_006f9eb0_Node
{
    fn_006f9eb0_Node* left;
    fn_006f9eb0_Node* parent;
    fn_006f9eb0_Node* right;
    std::pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo> value;
};

class fn_006f9eb0_Tree
{
public:
    int field_0;
    int field_4;
    fn_006f9eb0_Node* field_8;
    void fn_006f9eb0(fn_006f9eb0_Node* node);
};

// FUNCTION: STARFLEETOP 0x006f9eb0
void fn_006f9eb0_Tree::fn_006f9eb0(fn_006f9eb0_Node* node)
{
    for (fn_006f9eb0_Node* y = node; y != field_8; node = y) {
        fn_006f9eb0(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}

// The library's step forward (<xtree>), written as a specialization so its body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f9ef0
template<> void fn_006f9ef0_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}
