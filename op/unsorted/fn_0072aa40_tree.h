//	fn_0072aa40_tree.h: the tree whose range erase is 0x0072aa40 and single erase 0x0072b0b0.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0072aa40_tree_h
#define fn_0072aa40_tree_h 1

// HYPOTHESIS: the value of the tree below, 0xc bytes into its node; only its out-of-line
// destructor call at 0x0072a330 and its deleting destructor at 0x0072d230 are seen here, so its
// members are not known.
struct fn_0072a330_value
{
	void fn_0072a330();
	void* fn_0072d230( unsigned int flags );

	char	m_pad[0x4c];	// HYPOTHESIS: the size, from the node's colour byte at +0x58
};

// HYPOTHESIS: the library's red-black tree with a nil node per tree (head at +4, nil at +8,
// size at +0x10), as fn_00678ea0_tree in tControlAsset.cpp; its key and value types are not known.
struct fn_0072aa40_tree
{
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		fn_0072a330_value	value;
		char	color;
		char	isnil;
	};

	class iterator
	{
	public:
		iterator( node* n ) : m_node( n ) {}
		void fn_00723b90();
		iterator operator++( int ) { iterator tmp = *this; fn_00723b90(); return tmp; }
		bool operator!=( const iterator& other ) const { return m_node != other.m_node; }
		node* m_node;
	};

	iterator fn_0072aa40( iterator first, iterator last );
	iterator fn_0072b0b0( iterator where );
	// MATCH-ONLY: the library's inline _Erase; the out-of-line copy is 0x0072b510.
	void fn_0072b510( node* root )
	{
		for( node* y = root; y != m_nil; root = y )
		{
			fn_0072b510( y->right );
			y = y->left;
			root->value.fn_0072a330();
			operator delete( root );
		}
	}

	char	m_pad[4];
	node*	m_head;
	node*	m_nil;
	char	m_multi;
	int	m_size;
};

#endif // fn_0072aa40_tree_h
