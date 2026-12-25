// Unit:      unsorted/fn_00556AAC.cpp
// Functions: 0x00556aac to 0x00556fd0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005572ff_Pair.h"
#include <new>
#include <algorithm>
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner is unknown; only the float at +0x28 is read.
class fn_00556aac_owner
{
public:
	float fn_00556aac();

	char	pad00[0x28];
	float	m_28;
};

// FUNCTION: STARFLEETOP 0x00556aac
float fn_00556aac_owner::fn_00556aac()
{
	return m_28;
}

#include "unsorted/fn_00556ae8_tree.h"





// HYPOTHESIS: the tree's destructor, written as the __fastcall function its callers declare.
// FUNCTION: STARFLEETOP 0x00556ab0
void __fastcall fn_00556ab0( void* object )
{
	fn_00556ae8_tree* tree = (fn_00556ae8_tree*) object;
	tree->erase( fn_00556ae8_tree::iterator( tree->m_head->left ), fn_00556ae8_tree::iterator( tree->m_head ) );
	::operator delete( tree->m_head );
	tree->m_head = 0;
	tree->m_size = 0;
	::operator delete( tree->m_nil );
	tree->m_nil = 0;
}

// FUNCTION: STARFLEETOP 0x00556ae8
fn_00556ae8_tree::iterator fn_00556ae8_tree::erase( iterator first, iterator last )
{
	if( m_size == 0 || first.m_node != m_head->left || last.m_node != m_head )
	{
		while( first != last )
			fn_00556c26( first++ );
		return first;
	}
	else
	{
		fn_00556f98( m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}

// HYPOTHESIS: the library's tree _Copy of a subtree; the tree and the value's members are not
// known, only the node's size and the offsets of the value, the colour and the nil flag.
struct fn_00556f08_Node
{
	fn_00556f08_Node* m00_left;
	fn_00556f08_Node* m04_parent;
	fn_00556f08_Node* m08_right;
	double m10_value[23];
	char mc8_color;
	char mc9_isnil;
};

class fn_00556f08_Tree
{
public:
	fn_00556f08_Node* fn_00556f08(fn_00556f08_Node* x, fn_00556f08_Node* parent);

	char m00_pad[0x8];
	fn_00556f08_Node* m08_head;
};

#include "unsorted/fn_0053aab4_copy.h"
// FUNCTION: STARFLEETOP 0x00556b5c
void fn_00556ae8_tree::fn_00556b5c( const fn_00556ae8_tree& other )
{
#define FN_COPY( x, p ) ((fn_00556f08_Tree*)this)->fn_00556f08((fn_00556f08_Node*)(x), (fn_00556f08_Node*)(p))
	FN_0053AAB4_COPY_BODY( 0xc9, other, FN_COPY )
#undef FN_COPY
}

// HYPOTHESIS: the library's _Buynode(parent, colour) of that tree, with the node of 0x00556f08.
inline fn_00556f08_Node* fn_00556bc4_Buynode( fn_00556f08_Node* parent, char color )
{
	fn_00556f08_Node* y = (fn_00556f08_Node*)operator new( sizeof(fn_00556f08_Node) );
	y->m04_parent = parent;
	y->mc8_color = color;
	y->mc9_isnil = 0;
	return y;
}

// FUNCTION: STARFLEETOP 0x00556bc4
void fn_00556ae8_tree::fn_00556bc4()
{
#define FN_NIL ((fn_00556f08_Node*&)m_nil)
#define FN_HEAD ((fn_00556f08_Node*&)m_head)
	FN_NIL = fn_00556bc4_Buynode( 0, 1 );
	FN_NIL->mc9_isnil = 1;
	FN_NIL->m00_left = 0, FN_NIL->m08_right = 0;
	FN_HEAD = fn_00556bc4_Buynode( FN_NIL, 0 );
	FN_HEAD->m00_left = FN_HEAD, FN_HEAD->m08_right = FN_HEAD;
	m_size = 0;
#undef FN_NIL
#undef FN_HEAD
}

// HYPOTHESIS: the library's single-element tree erase, as 0x0055820c, for another value.
// FUNCTION: STARFLEETOP 0x00556c26
fn_00556ae8_tree::iterator fn_00556ae8_tree::fn_00556c26( iterator where )
{
	node* x;
	node* y = ( where++ ).m_node;
	node* z = y;
	if( y->left == m_nil )
		x = y->right;
	else if( y->right == m_nil )
		x = y->left;
	else
		y = _Min( y->right ), x = y->right;
	if( y != z )
	{
		z->left->parent = y;
		y->left = z->left;
		if( y == z->right )
			x->parent = y;
		else
		{
			x->parent = y->parent;
			y->parent->left = x;
			y->right = z->right;
			z->right->parent = y;
		}
		if( m_head->parent == z )
			m_head->parent = y;
		else if( z->parent->left == z )
			z->parent->left = y;
		else
			z->parent->right = y;
		y->parent = z->parent;
		std::swap( y->color, z->color );
		y = z;
	}
	else
	{
		x->parent = y->parent;
		if( m_head->parent == z )
			m_head->parent = x;
		else if( z->parent->left == z )
			z->parent->left = x;
		else
			z->parent->right = x;
		if( m_head->left != z )
			;
		else if( z->right == m_nil )
			m_head->left = z->parent;
		else
			m_head->left = _Min( x );
		if( m_head->right != z )
			;
		else if( z->left == m_nil )
			m_head->right = z->parent;
		else
			m_head->right = _Max( x );
	}
	if( y->color == 1 )
	{
		for( ; x != m_head->parent && x->color == 1; x = x->parent )
			if( x == x->parent->left )
			{
				node* w = x->parent->right;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00556fd0( x->parent );
					w = x->parent->right;
				}
				if( w->left->color == 1 && w->right->color == 1 )
				{
					w->color = 0;
					continue;
				}
				else if( w->right->color == 1 )
				{
					w->left->color = 1;
					w->color = 0;
					fn_00558526( w );
					w = x->parent->right;
				}
				w->color = x->parent->color;
				x->parent->color = 1;
				w->right->color = 1;
				fn_00556fd0( x->parent );
				break;
			}
			else
			{
				node* w = x->parent->left;
				if( w->color == 0 )
				{
					w->color = 1;
					x->parent->color = 0;
					fn_00558526( x->parent );
					w = x->parent->left;
				}
				if( w->right->color == 1 && w->left->color == 1 )
				{
					w->color = 0;
					continue;
				}
				else if( w->left->color == 1 )
				{
					w->right->color = 1;
					w->color = 0;
					fn_00556fd0( w );
					w = x->parent->left;
				}
				w->color = x->parent->color;
				x->parent->color = 1;
				w->left->color = 1;
				fn_00558526( x->parent );
				break;
			}
		x->color = 1;
	}
	((fn_005572ff_Pair*)&y->value)->~fn_005572ff_Pair();
	::operator delete( y );
	--m_size;
	return where;
}

// HYPOTHESIS: 0x00557180 constructs the value from another; it is declared with the value's
// address as its integer argument.
void fn_00557180(nDatabase::tID* _P, int32u _V);

// FUNCTION: STARFLEETOP 0x00556f08
fn_00556f08_Node* fn_00556f08_Tree::fn_00556f08(fn_00556f08_Node* x, fn_00556f08_Node* parent)
{
	fn_00556f08_Node* root = m08_head;
	if (!x->mc9_isnil)
	{
		char color = x->mc8_color;
		fn_00556f08_Node* y = (fn_00556f08_Node*)operator new(sizeof(fn_00556f08_Node));
		y->m04_parent = parent;
		y->mc9_isnil = 0;
		y->mc8_color = color;
		fn_00557180((nDatabase::tID*)&y->m10_value, (int32u)&x->m10_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_00556f08(x->m00_left, y);
		y->m08_right = fn_00556f08(x->m08_right, y);
	}
	return root;
}

// HYPOTHESIS: the subtree erase; each node's value is at +0x10.
// FUNCTION: STARFLEETOP 0x00556f98
void fn_00556ae8_tree::fn_00556f98( node* root )
{
	for ( node* y = root; y != m_nil; root = y )
	{
		fn_00556f98( y->right );
		y = y->left;
		( (fn_005572ff_Pair*)( (char*)root + 0x10 ) )->~fn_005572ff_Pair();
		::operator delete( root );
	}
}

// HYPOTHESIS: the tree's left rotation; many trees share this body.
// FUNCTION: STARFLEETOP 0x00556fd0
void fn_00556ae8_tree::fn_00556fd0( node* x )
{
	node* y = x->right;
	x->right = y->left;
	if( y->left != m_nil )
		y->left->parent = x;
	y->parent = x->parent;
	if( x == m_head->parent )
		m_head->parent = y;
	else if( x == x->parent->left )
		x->parent->left = y;
	else
		x->parent->right = y;
	y->left = x;
	x->parent = y;
}
