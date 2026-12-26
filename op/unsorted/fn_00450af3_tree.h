//	fn_00450af3_tree.h: the assignment (0x00450af3) of the library's set of tNotifiee pointers.

#ifndef fn_00450af3_tree_h
#define fn_00450af3_tree_h 1

#include <set>

#include "unsorted/fn_004832b3_elem.h"

typedef std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> > fn_00450b29_Tree;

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

class tNotifiee;

typedef std::_Tree<tNotifiee*, tNotifiee*, std::set<tNotifiee*>::_Kfn, std::less<tNotifiee*>, std::allocator<tNotifiee*> > fn_00450af3_Tree;

// The set's assignment. The linker folded its range erase with the one at 0x00450b29, and its
// copy is the one at 0x00450b9d.
// MATCH-ONLY: an inline specialization, so that in every unit both calls take the names those two are claimed under.
// FUNCTION: STARFLEETOP 0x00450af3
template<> inline fn_00450af3_Tree& fn_00450af3_Tree::operator=( const fn_00450af3_Tree& _X )
{
	if( this != &_X )
	{
		fn_00450b29_Tree* tree = (fn_00450b29_Tree*)this;
		tree->erase( tree->begin(), tree->end() );
		key_compare = _X.key_compare;
		( (fn_00450b9d_tree*)this )->fn_00450b9d( (const fn_00450b9d_tree&)_X );
	}
	return (*this);
}

#endif
