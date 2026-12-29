//	fn_00556ae8_tree.h: the tree whose range erase is 0x00556ae8.

#ifndef fn_00556ae8_tree_h
#define fn_00556ae8_tree_h 1

#include "unsorted/fn_00557011_Iterator.h"

// HYPOTHESIS: the range erase of a red-black tree laid out like fn_0053a73a_map's; the owning
// class is unknown. 0x00556c26 is its single-element erase, 0x00556f98 its subtree erase and
// 0x00557011 the iterator's increment.
class fn_00556ae8_tree
{
public:
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		// The value, a fn_005572ff_Pair, starts at +0x10.
		char	pad0c[4];
		double	value[23];
		char	color;	// 0 red, 1 black
		char	isnil;
	};

	class iterator
	{
	public:
		iterator( node* n ) : m_node( n ) {}
		iterator& dc_MoveToNext();
		iterator operator++( int ) { iterator tmp = *this; ((fn_00557011_Iterator*)this)->dc_MoveToNext(); return tmp; }
		bool operator!=( const iterator& other ) const { return m_node != other.m_node; }
		node* m_node;
	};

	iterator erase( iterator first, iterator last );
	iterator fn_00556c26( iterator where );
	void fn_00556f98( node* root );
	// HYPOTHESIS: the tree's assignment (0x005f3bbb) and its copy of another tree (0x00556b5c).
	fn_00556ae8_tree& operator=( const fn_00556ae8_tree& other );
	void fn_00556b5c( const fn_00556ae8_tree& other );
	// HYPOTHESIS: _Init(), with a nil node per tree.
	void fn_00556bc4();
	// HYPOTHESIS: clear(), which 0x005f289f calls on the tree it has just copied.
	void dc_ClearAuctionItems();

	// The left and the right rotation.
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );

	static node* _Min( node* p )
	{
		while( !p->left->isnil )
			p = p->left;
		return p;
	}
	static node* _Max( node* p )
	{
		while( !p->right->isnil )
			p = p->right;
		return p;
	}

	char	m_00[4];
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

#endif
