#ifndef fn_0055b247_tree_h
#define fn_0055b247_tree_h 1

#include "Common/Database/DatabaseID.h"

#include <string>

// HYPOTHESIS: the range erase of a red-black tree laid out like fn_0053a73a_map's; the owning
// class is unknown. 0x0055b4ec is its single-element erase, 0x0055b7d8 its subtree erase and
// 0x0055bbba the iterator's increment.
class fn_0055b247_tree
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
		void fn_0055bbba();
		iterator operator++( int ) { iterator tmp = *this; fn_0055bbba(); return tmp; }
		bool operator!=( const iterator& other ) const { return m_node != other.m_node; }
		node* m_node;
	};

	iterator erase( iterator first, iterator last );
	iterator fn_0055b4ec( iterator where );
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );
	void fn_0055b7d8( node* root );
	// HYPOTHESIS: the tree's destructor.
	void fn_0055b1d7();
	// HYPOTHESIS: _Init(); which of the two trees it belongs to is not known.
	void fn_0055b31d();
	// HYPOTHESIS: the clear and the operator[] of the map of strings by tID (0x0055bce5).
	void dc_ClearStrings();
	std::string& dc_GetOrInsertString( const nDatabase::tID& key );

	char	m_00[4];
	node*	m_head;
	node*	m_nil;
	bool	m_multi;
	unsigned int	m_size;
};

#endif
