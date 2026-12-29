//	fn_00558136_tree.h: the tree whose range erase is 0x00558136.
// Evidence:  its own functions (original class unknown)

#ifndef fn_00558136_tree_h
#define fn_00558136_tree_h 1

#include "unsorted/fn_005584ee_Tree.h"
#include "unsorted/fn_00558621_Pair.h"

// HYPOTHESIS: the range erase of a red-black tree laid out like fn_0053a73a_map's; the owning
// class is unknown. 0x0055820c is its single-element erase, 0x005584ee its subtree erase and
// 0x00558569 the iterator's increment.
class fn_00558136_tree
{
public:
	struct node
	{
		node*	left;
		node*	parent;
		node*	right;
		fn_00558621_Pair	value;
		char	color;	// 0 red, 1 black
		char	isnil;
	};

	class iterator : public fn_00558569_Iterator
	{
	public:
		iterator( node* n ) { ptr = (fn_00558569_Node*)n; }
		iterator operator++( int ) { iterator tmp = *this; fn_00558569(); return tmp; }
		bool operator!=( const iterator& other ) const { return ptr != other.ptr; }
	};

	iterator erase( iterator first, iterator last );
	void fn_005581aa();
	iterator fn_0055820c( iterator where );
	// The left and the right rotation.
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );

	// The library's node accessors and _Buynode.
	static node*& _Left( node* p ) { return p->left; }
	static node*& _Parent( node* p ) { return p->parent; }
	static node*& _Right( node* p ) { return p->right; }
	static char& _Color( node* p ) { return p->color; }
	static char& _Isnil( node* p ) { return p->isnil; }
	node*& _Lmost() { return _Left( m_head ); }
	node*& _Rmost() { return _Right( m_head ); }
	node* _Buynode( node* parent, char color )
	{
		node* s = (node*)::operator new( sizeof( node ) );
		_Parent( s ) = parent;
		_Color( s ) = color;
		_Isnil( s ) = false;
		return s;
	}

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

#endif // fn_00558136_tree_h
