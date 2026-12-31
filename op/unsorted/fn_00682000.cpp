// Unit:      unsorted/fn_00682000.cpp
// Functions: 0x00682a40 to 0x00682ed0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tInterpreter.h"
#include "unsorted/fn_00680270_value.h"
#include "unsorted/MapObject.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/less_ps.h"
#include "unsorted/fn_00683590_insert.h"

// tInterpreter's destructor is inline in unsorted/tInterpreter.h.

// HYPOTHESIS: a std::map tree's Erase(node), as at 0x006786d0: left at +0, right at +8, and the
// nil node at +8 of the tree.
struct fn_00682e90_Node
{
    fn_00682e90_Node* left;
    fn_00682e90_Node* parent;
    fn_00682e90_Node* right;
};

class fn_00682e90_Tree
{
public:
    int field_0;
    int field_4;
    fn_00682e90_Node* field_8;
    void fn_00682e90(fn_00682e90_Node* node);
    fn_00682e90_Node* Nil() { return field_8; }
};

extern std::map<char, long> g_00c692d8;

// MATCH-ONLY: the map type the executable's one copy of erase (0x00612e70) is named for; declared as
// a specialization, so that VC6 calls it and emits no copy of it.
typedef std::map<char, eMapObjectType>::_Imp fn_00682a40_base;
template<> fn_00682a40_base::iterator fn_00682a40_base::erase( iterator _P );

// MATCH-ONLY: the map's own _Erase (0x00682e90, claimed below as fn_00682e90), by the name that the
// map's destructor (unsorted/fn_00680000.cpp) calls it with; declared as a specialization, so that
// VC6 calls it and emits no copy of it.
typedef std::map<char, long>::_Imp fn_00682a40_named;
template<> void fn_00682a40_named::_Erase( _Nodeptr _X );
// MATCH-ONLY: likewise the members that the insert at 0x00682c10 calls out of line, by the names
// their addresses have.
template<> void fn_00682a40_named::_Lrotate( _Nodeptr _X );	// 0x00613b70
template<> void fn_00682a40_named::_Rrotate( _Nodeptr _X );	// 0x006d3d60
template<> void fn_00684120_tree::iterator::_Dec();	// 0x006847e0
template<> fn_006373b0_tree::_Nodeptr fn_006373b0_tree::_Buynode( _Nodeptr _Parg, char _Carg );	// 0x006373b0
template<> fn_006373b0_tree::iterator fn_006373b0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// 0x00682ed0
struct fn_00682a40_access : public fn_00682a40_named
{
	void	eraseRight( void *node ) { _Erase( (_Nodeptr)node ); }
};

// HYPOTHESIS: the tree of the variables' map at 0x00c692d8, whose _Erase is 0x00682e90; written on
// the tree its erase is folded with.
class fn_00682a40_tree : public fn_00682a40_base
{
public:
	// MATCH-ONLY: the iterator's ++, by the shared _Inc the original calls (0x00613c70).
	static iterator	next( iterator& it )
	{
		iterator old = it;
		( (fn_00613c70_tree::iterator&)it )._Inc();
		return old;
	}
	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr y = root; y != _Nil; root = y )
		{
			( (fn_00682a40_access *)this )->eraseRight( _Right( y ) );
			y = _Left( y );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase.
	iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( next( first ) );
			return first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
};

// The library's map around that tree.
// MATCH-ONLY: its calls to the tree are an inline level that VC6's choice of registers needs.
struct fn_00682a40_map
{
	typedef fn_00682a40_tree::iterator iterator;

	iterator	begin() { return m_tree.begin(); }
	iterator	end() { return m_tree.end(); }
	void	erase( iterator first, iterator last ) { m_tree.eraseRange( first, last ); }

	fn_00682a40_tree	m_tree;
};

// Deletes the script variables and empties their map.
// FUNCTION: STARFLEETOP 0x00682a40
void fn_00682a40()
{
	for ( fn_00682a40_map::iterator it = ( (fn_00682a40_map&)g_00c692d8 ).begin(); it != ( (fn_00682a40_map&)g_00c692d8 ).end();
		fn_00682a40_tree::next( it ) )
		delete (fn_00680270_value *)(*it).second;
	( (fn_00682a40_map&)g_00c692d8 ).erase( ( (fn_00682a40_map&)g_00c692d8 ).begin(), ( (fn_00682a40_map&)g_00c692d8 ).end() );
}

// FUNCTION: STARFLEETOP 0x00682b30
fn_00680270_value::~fn_00680270_value()
{
}

// The library's map constructor (<map>).
// FUNCTION: STARFLEETOP 0x00682b80
template<> std::map<char, long>::map( const std::less<char>& _Pred, const std::allocator<long>& _Al )
	: _Tr( _Pred, false, _Al )
{
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
void fn_emit_00682b80( void* place )
{
	new ( place ) std::map<char, long>( std::less<char>(), std::allocator<long>() );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00682bf0
void* tInterpreter::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tInterpreter::~tInterpreter();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// MATCH-ONLY: reaches the protected rotations that the original shares between its trees.
struct fn_00682c10_rotate : public fn_00682a40_named
{
	void	left( void* node ) { _Lrotate( (_Nodeptr)node ); }
	void	right( void* node ) { _Rrotate( (_Nodeptr)node ); }
};

// MATCH-ONLY: the library's _Insert, which the original expands once in 0x00682c10 and calls
// (0x00682ed0) elsewhere in it, as in 0x00683ef0.
struct fn_00682c10_access : public fn_006373b0_tree
{
	void	rotateLeft( _Nodeptr _X ) { ( (fn_00682c10_rotate*)this )->left( _X ); }
	void	rotateRight( _Nodeptr _X ) { ( (fn_00682c10_rotate*)this )->right( _X ); }
	iterator	insertNode( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
	{
		_Nodeptr _Z = _Buynode( _Y, _Red );
		_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
		std::_Construct( &_Value( _Z ), _V );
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

// The library's plain insert (<xtree>) of a map keyed by tString, with the first _Insert expanded.
// FUNCTION: STARFLEETOP 0x00682c10
fn_00683590_insert::_Pairib fn_00683590_insert::fn_00682c10( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _V.first, _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( ( (fn_00682c10_access*)this )->insertNode( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		( (fn_00684120_tree::iterator&)_P )._Dec();
	if ( key_compare( _Key( _P._Mynode() ), _V.first ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// HYPOTHESIS: the lower_bound of a map keyed by const tString* and compared by less_ps; the
// mapped type is not shown.
typedef std::map<const tString*, void*, less_ps>::_Imp fn_00682e40_base;
class fn_00682e40_tree : public fn_00682e40_base
{
public:
    iterator fn_00682e40( const tString* const& key );
};

// FUNCTION: STARFLEETOP 0x00682e40
fn_00682e40_tree::iterator fn_00682e40_tree::fn_00682e40( const tString* const& key )
{
    return lower_bound( key );
}

// FUNCTION: STARFLEETOP 0x00682e90
void fn_00682e90_Tree::fn_00682e90(fn_00682e90_Node* node)
{
    for (fn_00682e90_Node* y = node; y != Nil(); node = y) {
        fn_00682e90(y->right);
        y = y->left;
        operator delete(node);
    }
}
