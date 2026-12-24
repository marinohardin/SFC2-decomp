//	fn_00556ae8_tree.h: the tree whose range erase is 0x00556ae8.

#ifndef fn_00556ae8_tree_h
#define fn_00556ae8_tree_h 1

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
	};

	class iterator
	{
	public:
		iterator( node* n ) : m_node( n ) {}
		iterator& fn_00557011();
		iterator operator++( int ) { iterator tmp = *this; fn_00557011(); return tmp; }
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

	char	m_00[4];
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

#endif
