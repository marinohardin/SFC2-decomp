// Unit:      unsorted/fn_006DD000.cpp
// Functions: 0x006dd3b0 to 0x006ddee0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#include "unsorted/fn_006db000_string.h"

#include <list>
#include <map>
#include <set>

#include "unsorted/tElement_006d56b0.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006dbc40_Value.h"

#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006cf780_object.h"
#include "unsorted/fn_006dbd80_Value.h"
#include "unsorted/fn_006dc870_tree.h"
#include "unsorted/WONAPI__BigInteger.h"
#include "unsorted/fn_006dd800_Tree.h"
#include "unsorted/fn_006dd840_Tree.h"
#include "unsorted/fn_006dd900_Tree.h"
#include "unsorted/fn_006dd940_Tree.h"
#include "unsorted/fn_006dd420_tree.h"
#include "unsorted/fn_005d6fea_String.h"




// HYPOTHESIS: the library's lower_bound of a tree with an unsigned key; the key and value types are
// stand-ins.
struct fn_006dd3b0_less
{
	bool operator()(const unsigned int& _X, const unsigned int& _Y) const { return (_X < _Y); }
};
typedef std::set<unsigned int, fn_006dd3b0_less>::_Imp fn_006dd3b0_tree;

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006dd3b0
template<> fn_006dd3b0_tree::iterator fn_006dd3b0_tree::lower_bound( const unsigned int& _Kv )
{
	return (iterator(_Lbound(_Kv)));
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_006dd3b0_use( fn_006dd3b0_tree* tree, const unsigned int& key )
{
	fn_006dd3b0_tree::iterator ( fn_006dd3b0_tree::*member )( const unsigned int& ) = &fn_006dd3b0_tree::lower_bound;
	( tree->*member )( key );
}

// HYPOTHESIS: a std::map tree's _Erase(node) whose value needs no destruction. Its class is not
// known.
struct fn_006dd3e0_Node
{
	fn_006dd3e0_Node* left;
	fn_006dd3e0_Node* parent;
	fn_006dd3e0_Node* right;
};

class fn_006dd3e0_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd3e0_Node* field_8;
	void fn_006dd3e0(fn_006dd3e0_Node* node);
	fn_006dd3e0_Node* Nil() { return field_8; }
};

// FUNCTION: STARFLEETOP 0x006dd3e0
void fn_006dd3e0_Tree::fn_006dd3e0(fn_006dd3e0_Node* node)
{
	for (fn_006dd3e0_Node* y = node; y != Nil(); node = y) {
		fn_006dd3e0(y->right);
		y = y->left;
		operator delete(node);
	}
}

// The library's single-element tree erase (<xtree>), for the tree of the value 0x006dbcb0 destroys.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006dd420
template<> fn_006dd420_tree::iterator fn_006dd420_tree::erase( iterator _P )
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
	( (fn_006dbcb0_Value *)&_Value( _Y ) )->fn_006dbcb0();
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x006dd800
void fn_006dd800_Tree::fn_006dd800(fn_006dd800_Node* node)
{
	for (fn_006dd800_Node* y = node; y != field_8; node = y) {
		fn_006dd800(y->right);
		y = y->left;
		((fn_006dbcb0_Value*)node->value)->fn_006dbcb0();
		operator delete(node);
	}
}



















// FUNCTION: STARFLEETOP 0x006dd840
void fn_006dd840_Tree::fn_006dd840(fn_006dd840_Node* node)
{
	for (fn_006dd840_Node* y = node; y != field_8; node = y) {
		fn_006dd840(y->right);
		y = y->left;
		((fn_006d6200_Value*)node->value)->fn_006d6200();
		operator delete(node);
	}
}

// The library's erase of one element (<list>), for a list of thread pointers.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
class tThread;
// FUNCTION: STARFLEETOP 0x006dd880
template<> inline std::list<tThread*>::iterator std::list<tThread*>::erase( iterator _P )
{
	_Nodeptr _S = ( _P++ )._Mynode();
	_Acc::_Next( _Acc::_Prev( _S ) ) = _Acc::_Next( _S );
	_Acc::_Prev( _Acc::_Next( _S ) ) = _Acc::_Prev( _S );
	allocator.destroy( &_Acc::_Value( _S ) );
	_Freenode( _S );
	--_Size;
	return ( _P );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
void fn_006dd880_emit( std::list<tThread*>& list )
{
	list.erase( list.begin() );
}
#pragma inline_depth()

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does.
class tObject_006dd8c0
{
public:
	std::list<tElement_006d56b0>::iterator fn_006dd8c0( std::list<tElement_006d56b0>::iterator where );

	std::list<tElement_006d56b0> mList;
};

// FUNCTION: STARFLEETOP 0x006dd8c0
std::list<tElement_006d56b0>::iterator tObject_006dd8c0::fn_006dd8c0( std::list<tElement_006d56b0>::iterator where )
{
	mList.erase( where++ );
	return where;
}



















// FUNCTION: STARFLEETOP 0x006dd900
void fn_006dd900_Tree::fn_006dd900(fn_006dd900_Node* node)
{
	for (fn_006dd900_Node* y = node; y != field_8; node = y) {
		fn_006dd900(y->right);
		y = y->left;
		((fn_006dbc40_Value*)node->value)->fn_006dbc40();
		operator delete(node);
	}
}



















// FUNCTION: STARFLEETOP 0x006dd940
void fn_006dd940_Tree::fn_006dd940(fn_006dd940_Node* node)
{
	for (fn_006dd940_Node* y = node; y != field_8; node = y) {
		fn_006dd940(y->right);
		y = y->left;
		((fn_006dbd80_Value*)node->value)->fn_006dbd80();
		operator delete(node);
	}
}

// HYPOTHESIS: the library's _Construct(pointer, value) for the value 0x006dbcb0 destroys.
void fn_006de100( fn_006dbcb0_Value* _P, const fn_006dbcb0_Value& _V );

// HYPOTHESIS: the value starts with the string that orders the tree; 0x005d6fea compares two.
inline bool operator<( const fn_006dbcb0_Value& left, const fn_006dbcb0_Value& right )
{
	return ( (const fn_005d6fea_String&)left ).fn_005d6fea( (const fn_005d6fea_String&)right ) < 0;
}

// The library's tree insert step (link and rebalance, <xtree>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006dd980
template<> fn_006dd420_tree::iterator fn_006dd420_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const fn_006dbcb0_Value& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	fn_006de100( &_Value( _Z ), _V );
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

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
struct fn_006dd980_open : public fn_006dd420_tree
{
	void fn_006dd980_use( const fn_006dbcb0_Value& value );
};

#pragma inline_depth( 0 )
void fn_006dd980_open::fn_006dd980_use( const fn_006dbcb0_Value& value )
{
	_Insert( _Nil, _Head, value );
}
#pragma inline_depth()

// HYPOTHESIS: the library's _Construct(pointer, value) for the value 0x006dbd80 destroys.
void fn_006de240( fn_006dbd80_Value* _P, const fn_006dbd80_Value& _V );

#include "unsorted/fn_006dbd80_Value_less.h"
// The values' order is in the header above; empty lines keep the line numbers.




// The library's tree insert step, as 0x006dd980, for the tree of unsorted/fn_006dc870_tree.h.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006ddbd0
template<> fn_006dc870_tree::iterator fn_006dc870_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const fn_006dbd80_Value& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	fn_006de240( &_Value( _Z ), _V );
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

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
struct fn_006ddbd0_open : public fn_006dc870_tree
{
	void fn_006ddbd0_use( const fn_006dbd80_Value& value );
};

#pragma inline_depth( 0 )
void fn_006ddbd0_open::fn_006ddbd0_use( const fn_006dbd80_Value& value )
{
	_Insert( _Nil, _Head, value );
}
#pragma inline_depth()

#include "unsorted/fn_006dde80_Iterator.h"


















// The library's tree iterator decrement (<xtree>) for a map of strings to strings.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
typedef std::map<std::string, std::string>::_Imp fn_006dde20_tree;
// FUNCTION: STARFLEETOP 0x006dde20
template<> void fn_006dde20_tree::iterator::_Dec()
{
	if ( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if ( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

// FUNCTION: STARFLEETOP 0x006dde80
void fn_006dde80_Iterator::fn_006dde80()
{
	if (node->color == 0 && node->parent->parent == node)
		node = node->right;
	else if (!node->left->isnil) {
		fn_006dde80_Node* y = node->left;
		while (!y->right->isnil)
			y = y->right;
		node = y;
	}
	else {
		fn_006dde80_Node* y;
		while (node == (y = node->parent)->left)
			node = y;
		node = y;
	}
}

// The string copy as 0x006ddee0 has it for all but the first: _Tidy is called.
inline std::basic_string< char, std::char_traits< char >, std::allocator< char > >::basic_string( const basic_string& _X ) :
	_Al( _X._Al )
{
	_Tidy( false );
	fn_006dbde0( _X, 0, (size_type)-1 );
}

// MATCH-ONLY: a string whose copy has _Tidy expanded.
struct fn_006ddee0_string : public std::basic_string< char, std::char_traits< char >, std::allocator< char > >
{
	fn_006ddee0_string( const fn_006ddee0_string& other ) :
		std::basic_string< char, std::char_traits< char >, std::allocator< char > >( other, 0 )
	{
	}
};

// HYPOTHESIS: a value of 0x1a8 bytes that holds three strings and six big integers. Its class is
// not known, and the other members' types are only sizes. The part at +0x10 and the base up to
// +0xd8 are shown by where the copy stores its unwind states and how it addresses the members.
struct fn_006ddee0_Part
{
	std::basic_string< char, std::char_traits< char >, std::allocator< char > >	field_0;
	char	field_10[0x40];
	char	field_50[0x10];
	char	field_60[0x40];
	int	field_a0;
	int	field_a4;
};

struct fn_006ddee0_Base
{
	fn_006ddee0_string	field_0;
	fn_006ddee0_Part	field_10;
	std::basic_string< char, std::char_traits< char >, std::allocator< char > >	field_b8;
	int	field_c8;
	__int64	field_d0;
};

struct fn_006ddee0_Value : public fn_006ddee0_Base
{
	WONAPI::BigInteger	field_d8;
	WONAPI::BigInteger	field_f8;
	WONAPI::BigInteger	field_118;
	WONAPI::BigInteger	field_138;
	WONAPI::BigInteger	field_158;
	WONAPI::BigInteger	field_178;
	int	field_198;
	int	field_19c;
	bool	field_1a0;
	bool	field_1a1;
};

// HYPOTHESIS: the library's _Construct(pointer, value).
// FUNCTION: STARFLEETOP 0x006ddee0
void fn_006ddee0( fn_006ddee0_Value* _P, const fn_006ddee0_Value& _V )
{
	new ( (void*)_P ) fn_006ddee0_Value( _V );
}
