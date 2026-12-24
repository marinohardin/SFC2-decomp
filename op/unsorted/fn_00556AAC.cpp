// Unit:      unsorted/fn_00556AAC.cpp
// Functions: 0x00556aac to 0x00556fd0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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

// HYPOTHESIS: a reduced declaration of the value a node holds at +0x10; unsorted/fn_00557000.cpp
// declares its members and claims the destructor.
struct fn_005572ff_Pair
{
	~fn_005572ff_Pair();
};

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

	char	m_00[4];
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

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
