// Unit:      unsorted/fn_006DC000.cpp
// Functions: 0x006dc010 to 0x006dcfd0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#include "unsorted/fn_006dc4c0_owner.h"
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x006dc3a0 calls these four, which other units define
#define XSTRING_OUT_OF_LINE_ERASE
#define XSTRING_OUT_OF_LINE_GROW
#define XSTRING_OUT_OF_LINE_TIDY
#include "unsorted/fn_006db000_string.h"













#include <list>
#include <map>
#include <set>

#define TELEMENT_006DBC40_COPY	// MATCH-ONLY: 0x006dcd00 expands the element's copy constructor
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006d3b10_tree.h"

#include "unsorted/fn_0060ac82_tree.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006dbc40_Value.h"
#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006dbd80_Value.h"
#include "unsorted/fn_006dd800_Tree.h"
#include "unsorted/fn_006dd840_Tree.h"
#include "unsorted/fn_006dd900_Tree.h"
#include "unsorted/fn_006dd940_Tree.h"
#include "unsorted/tObject_006dbd80.h"

// The library's _Freeze of that string copy, with _Grow and _Tidy expanded.
// FUNCTION: STARFLEETOP 0x006dc010
void std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_006dc010()
{
	if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
		_GrowFreeze( _Len );
	if ( _Ptr != 0 )
		_Refcnt( _Ptr ) = _FROZEN;
}

#include "unsorted/fn_006dc090_Tree.h"
// The class is in the header above; empty lines keep the line numbers.







inline fn_0060ac82_tree::_Pairib fn_006dc090_Tree::insert( const node::value& _V )
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	// MATCH-ONLY: the key read as volatile: with the shared return below, VC6 otherwise reads it once
	// before the loop and gives it _V's register.
	const volatile unsigned long& _Kv = _V.first;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = _Kv < _Key( _X );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	// MATCH-ONLY: the library returns _Insert's result here when _Multi is set; the original has one
	// block for that return and the last one, which VC6 gives with this goto.
	iterator _P;
	if ( m0c[0] )
		goto insert;
	_P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( FUN_006e4360( _X, _Y, _V ), true ) );
	else
		_P.FUN_006d40d0();
	if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
	{
insert:
		return ( _Pairib( FUN_006e4360( _X, _Y, _V ), true ) );
	}
	return ( _Pairib( _P, false ) );
}

// HYPOTHESIS: the map's insert(const value_type&) (<map>), with the tree's (<xtree>) expanded.
// FUNCTION: STARFLEETOP 0x006dc090
fn_0060ac82_tree::_Pairib fn_006dc090_Tree::fn_006dc090( const node::value& _V )
{
	_Pairib _Ans = insert( _V );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

#define FN_006D6B60_TREE_NO_DESTROY	// MATCH-ONLY: the erases need none of the destructor's helpers
#include "unsorted/fn_006d6b60_tree.h"
#include "unsorted/fn_006dc150_tree.h"
#include "unsorted/fn_006dd3e0_Tree.h"

// MATCH-ONLY: the iterator's _Inc, by the shared copy the original calls (0x00613c70).
template<> inline void fn_006dc150_tree::iterator::_Inc()
{
	( (fn_00613c70_tree::iterator *)this )->_Inc();
}

// MATCH-ONLY: the single-element erase the original shares between its trees, 0x006dcfd0, given a
// node of another tree.
struct fn_006dc150_shared : public fn_006d6b60_tree
{
	void eraseNode( void* node ) { fn_006dcfd0( iterator( (_Nodeptr)node ) ); }
};

// The library's range erase (<xtree>) of a map of words, with the subtree erase (0x006dd3e0)
// expanded once.
// FUNCTION: STARFLEETOP 0x006dc150
template<> fn_006dc150_tree::iterator fn_006dc150_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_006dc150_shared *)this )->eraseNode( ( _F++ )._Mynode() );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd3e0_Tree *)this )->fn_006dd3e0( (fn_006dd3e0_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

#include "unsorted/fn_006dd420_tree.h"
extern template class std::_Tree< fn_006dbcb0_Value, fn_006dbcb0_Value, std::set< fn_006dbcb0_Value >::_Kfn, std::less< fn_006dbcb0_Value >, std::allocator< fn_006dbcb0_Value > >;	// MATCH-ONLY: emitted by unsorted/fn_006DD000.cpp
#include "unsorted/fn_006dbcb0_Value_less.h"
namespace std { template<> void _Construct( fn_006dbcb0_Value* _P, const fn_006dbcb0_Value& _V ); }	// MATCH-ONLY: called (0x006de100), never emitted here
// MATCH-ONLY: the iterator's _Dec, by the copy the original calls (0x006dde20).
template<> void std::map< std::string, std::string >::_Imp::iterator::_Dec();
template<> inline void fn_006dd420_tree::iterator::_Dec()
{
	( (std::map< std::string, std::string >::_Imp::iterator *)this )->_Dec();
}

// The library's insert of one value (<map>), with the tree's (<xtree>) expanded.
// MATCH-ONLY: on the tree whose _Insert (0x006dd980) the original calls.
// FUNCTION: STARFLEETOP 0x006dc200
template<> std::map< std::string, std::string >::_Pairib std::map< std::string, std::string >::insert( const value_type& _X )
{
	fn_006dd420_tree::_Pairib _Ans = ( (fn_006dd420_tree *)&_Tr )->insert( (const fn_006dbcb0_Value&)_X );
	return ( _Pairib( (const iterator&)_Ans.first, _Ans.second ) );
}

// MATCH-ONLY: exists only to make this unit emit the two members above; not a function of the
// original.
#pragma inline_depth( 0 )
void fn_emit_006dc150( fn_006dc150_tree& tree, const fn_006dc150_tree::iterator& first, const fn_006dc150_tree::iterator& last,
	std::map< std::string, std::string >& map, const std::map< std::string, std::string >::value_type& value )
{
	tree.erase( first, last );
	map.insert( value );
}
#pragma inline_depth()

// HYPOTHESIS: the library's range erase of that tree, with the subtree erase (0x006dd800)
// inlined once.
// MATCH-ONLY: written as a member of a derived class, with that loop spelled out, because VC6
// emits no unused inline member.
#include "unsorted/fn_006dc2f0_Tree.h"
// The class is in the header above; empty lines keep the line numbers.




// FUNCTION: STARFLEETOP 0x006dc2f0
fn_006dc2f0_Tree::iterator fn_006dc2f0_Tree::fn_006dc2f0( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd800_Tree *)this )->fn_006dd800( (fn_006dd800_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbcb0_Value *)&_Value( _X ) )->fn_006dbcb0();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

namespace std
{
// MATCH-ONLY: nothing, for 0x006dc3a0, as in 0x006da080. VC6 shares its limit on inlining among the
// calls still to come; with these it calls wmemcpy in the first string, as the original does.
inline void fn_006dc3a0_nothing()
{
}

// MATCH-ONLY: the original expands assign for the first of two strings and calls it for the second;
// the constructor below is the first's, and this is the body of assign( _X, 0, npos ).
template<> inline wstring& wstring::assign( const wstring& _X )
{
	const size_type _P = 0, _M = (size_type)-1;
	if ( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if ( _M < _N )
		_N = _M;
	if ( this == &_X )
		erase( (size_type)( _P + _N ), (size_type)-1 ), erase( 0, _P );
	else if ( 0 < _N && _N == _X.size() && _Refcnt( _X.c_str() ) < _FROZEN - 1
		&& allocator == _X.allocator )
	{
		_Tidy( true );
		_Ptr = (wchar_t*)_X.c_str();
		_Len = _X.size();
		_Res = _X.capacity();
		++_Refcnt( _Ptr );
	}
	else if ( _Grow( _N, true ) )
	{
		char_traits<wchar_t>::copy( _Ptr, &_X.c_str()[_P], _N );
#pragma inline_depth( 0 )	// MATCH-ONLY: the original calls _Eos (0x006dcfb0) here
		_Eos( _N );
#pragma inline_depth()
		fn_006dc3a0_nothing();
		fn_006dc3a0_nothing();
		fn_006dc3a0_nothing();
		fn_006dc3a0_nothing();
	}
	return ( *this );
}
template<> inline wstring::basic_string( const wstring& _X ) : allocator( _X.allocator )
{
	// MATCH-ONLY: operator= for the library's assign( _X, 0, npos ): it puts the body at the same depth
	// of expansion.
	_Tidy(), operator=( _X );
}

// The library's constructor of a pair of two wide strings (<utility>).
// FUNCTION: STARFLEETOP 0x006dc3a0
template<> pair< const wstring, wstring >::pair( const wstring& _V1, const wstring& _V2 ) :
	first( _V1 ), second( _V2, 0, (wstring::size_type)-1, (const std::allocator<wchar_t>&)_V2 )
{
}
}

// MATCH-ONLY: exists only to make this unit emit the constructor above; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006dc3a0( const std::wstring& key, const std::wstring& value )
{
	new std::pair< const std::wstring, std::wstring >( key, value );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x006dc4c0
void fn_006dc4c0_owner::fn_006dc4c0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dc4c0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dc4c0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

#include "unsorted/fn_006dce00_owner.h"
// The iterator step's class is in the header above; empty lines keep the line numbers.

















// HYPOTHESIS: as 0x006dc2f0, for the tree 0x006d34a0 erases one element of; the subtree erase is
// 0x006dd840. A second copy of 0x006d3880.
#include "unsorted/fn_006dc510_Tree.h"
// The class is in the header above; empty lines keep the line numbers.




// FUNCTION: STARFLEETOP 0x006dc510
fn_006dc510_Tree::iterator fn_006dc510_Tree::fn_006dc510( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_006d34a0_Tree *)this )->fn_006d34a0( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd840_Tree *)this )->fn_006dd840( (fn_006dd840_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006d6200_Value *)&_Value( _X ) )->fn_006d6200();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// HYPOTHESIS: as 0x006dc2f0, for the tree 0x006d2e00 erases one element of; the subtree erase is
// 0x006dd900. A second copy of 0x006d31e0.
#include "unsorted/fn_006dc5d0_Tree.h"
// The class is in the header above; empty lines keep the line numbers.




// FUNCTION: STARFLEETOP 0x006dc5d0
fn_006dc5d0_Tree::iterator fn_006dc5d0_Tree::fn_006dc5d0( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_006d2e00_Tree *)this )->fn_006d2e00( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd900_Tree *)this )->fn_006dd900( (fn_006dd900_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbc40_Value *)&_Value( _X ) )->fn_006dbc40();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// The library's tree iterator increment (<xtree>), the copy the trees with 4-byte values share.
// FUNCTION: STARFLEETOP 0x006dc680
template<> void fn_006dc680_tree::iterator::_Inc()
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

// HYPOTHESIS: the element of a list whose nodes are 0xc bytes; its class is not known.
struct fn_006dc6d0_Value
{
	unsigned long	field_0;
};

// MATCH-ONLY: that list's _Construct by the copy its insert calls, 0x006d4130.
namespace std
{
template<> inline void _Construct( fn_006dc6d0_Value* _P, const fn_006dc6d0_Value& _V )
{
	fn_006d4130( (fn_006d3b10_tree::value_type*)_P, *(const fn_006d3b10_tree::value_type*)&_V );
}
}

// FUNCTION: STARFLEETOP 0x006dc6d0
std::list< fn_006dc6d0_Value >::list( const std::allocator< fn_006dc6d0_Value >& al ) :
	allocator( al ), _Head( _Buynode() ), _Size( 0 )
{
}

// The library's insert of one element (<list>), for that list; 0x006d4130 copies the element.
// FUNCTION: STARFLEETOP 0x006dc700
std::list< fn_006dc6d0_Value >::iterator std::list< fn_006dc6d0_Value >::insert( iterator _P, const fn_006dc6d0_Value& _X )
{
	// MATCH-ONLY: _Buynode( _S, _Acc::_Prev( _S ) ) spelled out; the original has no test of its
	// first argument here, and VC6 keeps one when the call is written.
	_Nodeptr _S = _P._Mynode();
	_Nodeptr _Parg = _Acc::_Prev( _S );
	_Nodeptr _N = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _N ) = _S;
	_Acc::_Prev( _N ) = _Parg != 0 ? _Parg : _N;
	_Acc::_Prev( _S ) = _N;
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// MATCH-ONLY: exists only to make this unit emit the two members above; not a function of the
// original.
#pragma inline_depth( 0 )
void fn_emit_006dc6d0( const std::allocator< fn_006dc6d0_Value >& al, const fn_006dc6d0_Value& value )
{
	std::list< fn_006dc6d0_Value >* l = new std::list< fn_006dc6d0_Value >( al );
	l->insert( l->begin(), value );
}
#pragma inline_depth()

// HYPOTHESIS: what this counted pointer points at; only its count is used.
class fn_006dc760_Value;

// The counted pointer's constructor from a raw pointer.
// FUNCTION: STARFLEETOP 0x006dc760
WONAPI::SmartPtr< fn_006dc760_Value >::SmartPtr( fn_006dc760_Value* value ) :
	m_value( value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0 )
{
}

// MATCH-ONLY: exists only to make this unit emit the constructor above; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006dc760( fn_006dc760_Value* value )
{
	new WONAPI::SmartPtr< fn_006dc760_Value >( value );
}
#pragma inline_depth()

// HYPOTHESIS: the tree 0x006dc870 erases one element of, as the one of 0x006dd420.
// MATCH-ONLY: its iterator's _Inc, by the copy the original calls.
#include "unsorted/fn_006dc870_tree.h"
template<> inline void fn_006dc870_tree::iterator::_Inc()
{
	( (fn_006dce00_owner *)this )->fn_006dce00();
}

#include "unsorted/fn_006d5300_tree.h"
#include "unsorted/fn_006dbd80_Value_less.h"
#include "unsorted/fn_006dde80_Iterator.h"

// MATCH-ONLY: the iterator's _Dec, by the copy the original calls.
template<> inline void fn_006dc870_tree::iterator::_Dec()
{
	( (fn_006dde80_Iterator *)this )->fn_006dde80();
}

// The library's _Construct for that value, 0x006de240, by the name it is claimed with.
void fn_006de240( fn_006dbd80_Value* _P, const fn_006dbd80_Value& _V );
namespace std
{
template<> inline void _Construct( fn_006dbd80_Value* _P, const fn_006dbd80_Value& _V )
{
	fn_006de240( _P, _V );
}
}

// The map's insert of one value (<map>), with the tree's (<xtree>) expanded.
// FUNCTION: STARFLEETOP 0x006dc790
fn_006d5300_tree::_Pairib fn_006d5300_tree::fn_006dc790( const fn_006d5300_value& _V )
{
	_Pairib _Ans = insert( (const fn_006dbd80_Value&)_V );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// The library's single-element tree erase (<xtree>), for that tree.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006dc870
template<> fn_006dc870_tree::iterator fn_006dc870_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	( (tObject_006dbd80 *)&_Value( _Y ) )->~tObject_006dbd80();
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

#include "unsorted/fn_006dcc50_Tree.h"
// The class is in the header above; empty lines keep the line numbers.





// FUNCTION: STARFLEETOP 0x006dcc50
fn_006dcc50_Tree::iterator fn_006dcc50_Tree::fn_006dcc50( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd940_Tree *)this )->fn_006dd940( (fn_006dd940_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbd80_Value *)&_Value( _X ) )->fn_006dbd80();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// HYPOTHESIS: the element is a counted pointer to a fn_0046de63_Object; a copy takes its own
// reference with 0x006dcde0, which returns the object.
inline tElement_006dbc40::tElement_006dbc40( const tElement_006dbc40& other ) :
	field_0( other.field_0 ? (int)( (fn_0046de63_Object *)other.field_0 )->fn_006dcde0() : 0 )
{
}

// HYPOTHESIS: what the map around the tree of 0x006dc870 maps its 20-byte key to: the list
// tObject_006dbd80 destroys at +0x18, with four bytes before it.
struct fn_006dcd00_Value
{
	unsigned long	field_0;
	std::list< tElement_006dbc40 >	mList;
};

// The list's insert of one element (<list>), as 0x006dc700.
// MATCH-ONLY: _Buynode spelled out; the original has no test of its first argument here.
template<> inline std::list< tElement_006dbc40 >::iterator std::list< tElement_006dbc40 >::insert( iterator _P, const tElement_006dbc40& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Nodeptr _Parg = _Acc::_Prev( _S );
	_Nodeptr _N = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _N ) = _S;
	_Acc::_Prev( _N ) = _Parg != 0 ? _Parg : _N;
	_Acc::_Prev( _S ) = _N;
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// The library's constructor of that map's pair (<utility>), with the list's copy expanded.
// FUNCTION: STARFLEETOP 0x006dcd00
std::pair< const fn_006cf290_object, fn_006dcd00_Value >::pair( const fn_006cf290_object& _V1, const fn_006dcd00_Value& _V2 ) :
	first( _V1 ), second( _V2 )
{
}

// MATCH-ONLY: exists only to make this unit emit the constructor above; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006dcd00( const fn_006cf290_object& key, const fn_006dcd00_Value& value )
{
	new std::pair< const fn_006cf290_object, fn_006dcd00_Value >( key, value );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x006dcde0
fn_0046de63_Object* fn_0046de63_Object::fn_006dcde0()
{
	::InterlockedIncrement( &fRefCount );
	return this;
}

// FUNCTION: STARFLEETOP 0x006dce00
void fn_006dce00_owner::fn_006dce00()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dce00_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dce00_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

#include "unsorted/fn_006dce50_owner.h"
// The declaration is in that header; the blank lines keep this unit's line numbers.

















// FUNCTION: STARFLEETOP 0x006dce50
void fn_006dce50_owner::fn_006dce50()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dce50_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dce50_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

#include "unsorted/fn_006dced0_owner.h"
// The declaration is in that header; the blank lines keep this unit's line numbers.

















// HYPOTHESIS: the element of a list whose nodes are 0x10 bytes; its class is not known.
struct fn_006dcea0_Value
{
	char	field_0[8];
};

// FUNCTION: STARFLEETOP 0x006dcea0
std::list< fn_006dcea0_Value >::_Nodeptr std::list< fn_006dcea0_Value >::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}

// MATCH-ONLY: exists only to make this unit emit the member above; not a function of the original.
class fn_emit_006dcea0_list : public std::list< fn_006dcea0_Value >
{
public:
	void fn_emit_006dcea0();
};

#pragma inline_depth( 0 )
void fn_emit_006dcea0_list::fn_emit_006dcea0()
{
	_Buynode( 0, 0 );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x006dced0
void fn_006dced0_owner::fn_006dced0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dced0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dced0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// The traits' copy of that string copy, character by character.
// FUNCTION: STARFLEETOP 0x006dcf20
char* fn_006dcf20( char* _U, const char* _V, unsigned int _N )
{
	char* _S = _U;
	for ( ; 0 < _N; --_N, ++_U, ++_V )
		*_U = *_V;
	return ( _S );
}

// The traits' move of that string copy.
// FUNCTION: STARFLEETOP 0x006dcf50
char* fn_006dcf50( char* _U, const char* _V, unsigned int _N )
{
	char* _S = _U;
	if ( _V < _U && _U < _V + _N )
		for ( _U += _N, _V += _N; 0 < _N; --_N )
			*--_U = *--_V;
	else
		for ( ; 0 < _N; --_N, ++_U, ++_V )
			*_U = *_V;
	return ( _S );
}

// The library's single-element tree erase (<xtree>), for the tree of the map 0x006d6b60 destroys.
// FUNCTION: STARFLEETOP 0x006dcfd0
fn_006d6b60_tree::iterator fn_006d6b60_tree::fn_006dcfd0( iterator where )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( where++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Freenode( _Y );
	--_Size;
	return ( where );
}
