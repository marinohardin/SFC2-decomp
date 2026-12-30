#ifndef fn_0055b36d_tree_h
#define fn_0055b36d_tree_h 1

// HYPOTHESIS: the range erase of another such tree. 0x0055b810 is its single-element erase,
// 0x0055bb82 its subtree erase and 0x0055bbec the iterator's increment.
class fn_0055b36d_tree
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
		void fn_0055bbec();
		iterator operator++( int ) { iterator tmp = *this; fn_0055bbec(); return tmp; }
		bool operator!=( const iterator& other ) const { return m_node != other.m_node; }
		node* m_node;
	};

	iterator erase( iterator first, iterator last );
	iterator fn_0055b810( iterator where );
	void fn_0055bb82( node* root );
	// HYPOTHESIS: the left and the right rotation, as fn_0055b247_tree's.
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );
	// HYPOTHESIS: the tree's destructor.
	void fn_0055b20f();
	// HYPOTHESIS: the clear of the map of stores states by tID (0x0055bd9d).
	void dc_ClearStores();

	char	m_00[4];
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

#endif
