// Unit:      unsorted/fn_0045092A.cpp
// Functions: 0x0045092a to 0x00450d17, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <set>
#include <new>

#include "unsorted/fn_004832b3_elem.h"

#include "unsorted/fn_00450ae5_Object.h"
#include "unsorted/fn_004d1fcf_owner.h"








// FUNCTION: STARFLEETOP 0x00450ae5
int fn_00450ae5_Object::fn_00450ae5( int index )
{
	return m_138[index];
}

typedef std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> > fn_00450b29_Tree;

// The set's range erase, which the destructor 0x004832b3 calls.

// It is defined and claimed in unsorted/fn_004832b3_elem.h.

















template class std::set<fn_004832b3_elem>;	// MATCH-ONLY: makes VC6 emit the range erase above out of line

// HYPOTHESIS: a hand-written tree as fn_0053a6cc_map's, with a four-byte value (the node's flag is
// at +0x11); owner unknown. This copies another tree's nodes.
struct fn_00450b9d_tree
{
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		int	value;
		char	color;
		char	isnil;
	};

	void fn_00450b9d( const fn_00450b9d_tree& other );
	node* fn_00450c37( node* root, node* parent );
	static node* _Buynode( node* parent, char color )
	{
		node* s = (node*)operator new( sizeof( node ) );
		s->isnil = 0;
		s->parent = parent;
		s->color = color;
		return s;
	}

	static node* _Min( node* p ) { while( !p->left->isnil ) p = p->left; return p; }
	static node* _Max( node* p ) { while( !p->right->isnil ) p = p->right; return p; }
	node*& _Root() const { return m_head->parent; }
	node*& _Lmost() const { return m_head->left; }
	node*& _Rmost() const { return m_head->right; }

	int	m_00;
	node*	m_head;
	node*	m_nil;
	int	m_0c;
	int	m_size;
};

// FUNCTION: STARFLEETOP 0x00450b9d
void fn_00450b9d_tree::fn_00450b9d( const fn_00450b9d_tree& other )
{
	_Root() = fn_00450c37( other._Root(), m_head );
	m_size = other.m_size;
	if( _Root() != m_nil )
	{
		_Lmost() = _Min( _Root() );
		_Rmost() = _Max( _Root() );
	}
	else
	{
		_Lmost() = m_head, _Rmost() = m_head;
	}
}

// HYPOTHESIS: the element type is int; the list destructor 0x005d6a72 calls this range erase.
// FUNCTION: STARFLEETOP 0x00450bff
template<> std::list<int>::iterator std::list<int>::erase( iterator _F, iterator _L )
{
	while ( _F != _L )
		erase( _F++ );
	return ( _F );
}

template class std::list<int>;	// MATCH-ONLY: makes VC6 emit the range erase above out of line

// FUNCTION: STARFLEETOP 0x00450c37
fn_00450b9d_tree::node* fn_00450b9d_tree::fn_00450c37( node* root, node* parent )
{
	node* newroot = m_nil;
	if( !root->isnil )
	{
		node* s = _Buynode( parent, root->color );
		new( &s->value ) int( root->value );
		s->left = m_nil;
		s->right = m_nil;
		if( newroot == m_nil )
			newroot = s;
		s->left = fn_00450c37( root->left, s );
		s->right = fn_00450c37( root->right, s );
	}
	return newroot;
}
