// Unit:      unsorted/fn_0055DC6C.cpp
// Functions: 0x0055dc6c to 0x0055dfe3, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>

// MATCH-ONLY: the original's library's _Min and _Max, which stop at a node's nil flag (+0x21);
// the toolchain's compare with a static nil node instead. Left is at +0x0, right at +0x8.
template<class _Np> inline _Np fn_TreeMin( _Np _P )
{
	while ( !*( (char*)*(_Np*)_P + 0x21 ) )
		_P = *(_Np*)_P;
	return ( _P );
}

template<class _Np> inline _Np fn_TreeMax( _Np _P )
{
	while ( !*( (char*)*( (_Np*)_P + 2 ) + 0x21 ) )
		_P = *( (_Np*)_P + 2 );
	return ( _P );
}

typedef std::map<unsigned long, unsigned long>::_Imp fn_0055dca2_tree;

#include "unsorted/fn_005fb14e_tree.h"
template<> fn_0055dd78_tree::iterator fn_0055dd78_tree::erase( iterator _P );

// The tree's _Erase; empty lines keep the line numbers.
#include "unsorted/fn_0055e064_tree.h"





template<> fn_0055dca2_tree::iterator fn_0055dca2_tree::erase( iterator _F, iterator _L );

// HYPOTHESIS: the assignment of the map whose range erase is 0x0055dca2; the comparison byte is
// at +1 and 0x0055dd16 copies the other tree's nodes.
struct fn_0055dc6c_map
{
	fn_0055dc6c_map& fn_0055dc6c( const fn_0055dc6c_map& other );
	void fn_0055dd16( const fn_0055dc6c_map& other );

	char m_00;
	char m_comp;
};

// FUNCTION: STARFLEETOP 0x0055dc6c
fn_0055dc6c_map& fn_0055dc6c_map::fn_0055dc6c( const fn_0055dc6c_map& other )
{
	if( this != &other )
	{
		fn_0055dca2_tree* tree = (fn_0055dca2_tree*)this;
		tree->erase( tree->begin(), tree->end() );
		m_comp = other.m_comp;
		fn_0055dd16( other );
	}
	return *this;
}

// HYPOTHESIS: the library's range erase of the tree of a map of two 4-byte types (see
// unsorted/fn_005C89BE.cpp); 0x0055e064 is its _Erase.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0055dca2
template<> fn_0055dca2_tree::iterator fn_0055dca2_tree::erase( iterator _F, iterator _L )
{
	// MATCH-ONLY: the size sits at +0x10 and the nil node at +0x8 in the original's library.
	if ( *(size_type*)( (char*)this + 0x10 ) == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			// MATCH-ONLY: the one-node erase is the body claimed at 0x0055dd78.
			((fn_0055dd78_tree*)this)->erase( *(fn_0055dd78_tree::iterator*)&( _F++ ) );
		return ( _F );
	}
	else
	{
		((fn_0055e064_tree*)this)->fn_0055e064( (fn_0055e064_node*)_Root() );
		_Root() = *(_Nodeptr*)( (char*)this + 8 ), *(size_type*)( (char*)this + 0x10 ) = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// MATCH-ONLY: never called; makes VC6 emit the range erase above.
void fn_0055dca2_use( fn_0055dca2_tree* tree )
{
	tree->erase( tree->begin(), tree->end() );
}

#include "unsorted/fn_0053aab4_copy.h"
// HYPOTHESIS: the library's tree _Copy of a subtree; the tree and the value's members are not
// known, only the node's size and the offsets of the value, the colour and the nil flag.
struct fn_0055dfe3_Node
{
	fn_0055dfe3_Node* m00_left;
	fn_0055dfe3_Node* m04_parent;
	fn_0055dfe3_Node* m08_right;
	char m0c_value[0x14];
	char m20_color;
	char m21_isnil;
};

class fn_0055dfe3_Tree
{
public:
	fn_0055dfe3_Node* fn_0055dfe3(fn_0055dfe3_Node* x, fn_0055dfe3_Node* parent);

	char m00_pad[0x8];
	fn_0055dfe3_Node* m08_head;
};

// FUNCTION: STARFLEETOP 0x0055dd16
void fn_0055dc6c_map::fn_0055dd16( const fn_0055dc6c_map& other )
{
#define FN_COPY( x, p ) ((fn_0055dfe3_Tree*)this)->fn_0055dfe3((fn_0055dfe3_Node*)(x), (fn_0055dfe3_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0x21, other, FN_COPY )
#undef FN_COPY
}

// HYPOTHESIS: the library's single-element tree erase; the value's destructor (0x005f762d) only frees
// a key string, so a map of string to int stands in.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0055dd78
template<> std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int, fn_0055dd78_less>::_Kfn, fn_0055dd78_less, std::allocator<int> >::iterator std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int, fn_0055dd78_less>::_Kfn, fn_0055dd78_less, std::allocator<int> >::erase( iterator _P )
{
	// MATCH-ONLY: the nil node is read from the object (+0x8) and a node's nil flag from +0x21,
	// where the original's library kept them; the toolchain's xtree has neither.
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Left( _Y );
	else
		_Y = fn_TreeMin( _Right( _Y ) ), _X = _Right( _Y );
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
		std::swap( *( (char*)_Y + 0x20 ), *( (char*)_Z + 0x20 ) );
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
		else if ( _Right( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = fn_TreeMin( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = fn_TreeMax( _X );
	}
	// MATCH-ONLY: the colour is a byte at +0x20 (red 0, black 1) and the size sits at +0x10 in the
	// original's library.
	if ( *( (char*)_Y + 0x20 ) == 1 )
	{
		for ( ; _X != _Root() && *( (char*)_X + 0x20 ) == 1; _X = _Parent( _X ) )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( *( (char*)_Left( _W ) + 0x20 ) == 1 && *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Left( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Rrotate( _W );
					_W = _Right( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Right( _W ) + 0x20 ) = 1;
				_Lrotate( _Parent( _X ) );
				break;
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( *( (char*)_Right( _W ) + 0x20 ) == 1 && *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Right( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Lrotate( _W );
					_W = _Left( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Left( _W ) + 0x20 ) = 1;
				_Rrotate( _Parent( _X ) );
				break;
			}
		*( (char*)_X + 0x20 ) = 1;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--*(size_type*)( (char*)this + 0x10 );
	return ( _P );
}


struct fn_0055e1cd_elem;
void fn_0055e1a0(fn_0055e1cd_elem* _P, const fn_0055e1cd_elem& _V);

// FUNCTION: STARFLEETOP 0x0055dfe3
fn_0055dfe3_Node* fn_0055dfe3_Tree::fn_0055dfe3(fn_0055dfe3_Node* x, fn_0055dfe3_Node* parent)
{
	fn_0055dfe3_Node* root = m08_head;
	if (!x->m21_isnil)
	{
		char color = x->m20_color;
		fn_0055dfe3_Node* y = (fn_0055dfe3_Node*)operator new(sizeof(fn_0055dfe3_Node));
		y->m04_parent = parent;
		y->m21_isnil = 0;
		y->m20_color = color;
		fn_0055e1a0((fn_0055e1cd_elem*)&y->m0c_value, *(const fn_0055e1cd_elem*)&x->m0c_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_0055dfe3(x->m00_left, y);
		y->m08_right = fn_0055dfe3(x->m08_right, y);
	}
	return root;
}
