#include "unsorted/tListBox_Base.h"
// MATCH-ONLY: a header above defines nil; this file uses it as a member name.
#undef nil

// HYPOTHESIS: tree and node layouts are inferred; original class names are unknown.
struct Node_004c6dc1 {
    Node_004c6dc1* left;
    Node_004c6dc1* parent;
    Node_004c6dc1* right;
};
class Tree_004c6dc1 {
public:
    void* unused;
    Node_004c6dc1* head;
    Node_004c6dc1* nil;
    void fn_004c6f08(Node_004c6dc1* node);
	struct iterator
	{
		iterator() {}
		iterator( Node_004c6dc1* p ) : mPtr( p ) {}
		void fn_005ea7c6();
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		Node_004c6dc1* mPtr;
	};
	iterator fn_004c6df9( iterator first, iterator last );
	iterator fn_005d6c06( iterator it );
    bool multi;
    unsigned int mSize;
};

// The destructor of the list box colours' map tree; its range erase is 0x004c6df9.
// MATCH-ONLY: written as a specialization over this unit's tree layout.
// FUNCTION: STARFLEETOP 0x004c6dc1
template<> std::_Tree< int, std::pair<const int, c_tListBox_Base_Colors >, std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::_Kfn, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::~_Tree()
{
	Tree_004c6dc1* t = (Tree_004c6dc1*)this;
	t->fn_004c6df9( Tree_004c6dc1::iterator( t->head->left ), Tree_004c6dc1::iterator( t->head ) );
	::operator delete( t->head );
	t->head = 0;
	t->mSize = 0;
	::operator delete( t->nil );
	t->nil = 0;
}

typedef std::_Tree< int, std::pair<const int, c_tListBox_Base_Colors >, std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::_Kfn, std::less<int>, std::allocator< c_tListBox_Base_Colors > > fn_004c6dc1_tree;

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
#pragma inline_depth(0)
void fn_004c6dc1_use( fn_004c6dc1_tree* tree )
{
	tree->fn_004c6dc1_tree::~fn_004c6dc1_tree();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x004c6df9
Tree_004c6dc1::iterator Tree_004c6dc1::fn_004c6df9( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == head->left && last.mPtr == head )
	{
		fn_004c6f08( head->parent );
		head->parent = nil;
		mSize = 0;
		head->left = head;
		head->right = head;
		first = iterator( head->left );
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first.fn_005ea7c6();
			fn_005d6c06( it );
		}
	}
	return first;
}

// The game's out-of-line copy of the library's tree insert (<xtree>), for the list box colours.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004c6e6d
template<> std::pair< std::_Tree< int, std::pair<const int, c_tListBox_Base_Colors >, std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::_Kfn, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::iterator, bool > std::_Tree< int, std::pair<const int, c_tListBox_Base_Colors >, std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::_Kfn, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::insert( const value_type & _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X); }
	if (_Multi)
		return (_Pairib(_Insert(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(_Insert(_X, _Y, _V), true));
	else
		--_P;
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(_Insert(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_004c6e6d_use( std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > > * tree, const std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::value_type & value )
{
	tree->insert( value );
}

// FUNCTION: STARFLEETOP 0x004c6f08
void Tree_004c6dc1::fn_004c6f08(Node_004c6dc1* node)
{
    Node_004c6dc1* current = node;
    if (node != nil) {
        do {
            fn_004c6f08(current->right);
            current = current->left;
            operator delete(node);
            node = current;
        } while (current != nil);
    }
}

// HYPOTHESIS: the node and tree layouts as this copy of the insert uses them (a colour byte at
// +0x24, a second byte at +0x25, the nil node at +8).
struct fn_004c6f38_node
{
	fn_004c6f38_node* m_left;
	fn_004c6f38_node* m_parent;
	fn_004c6f38_node* m_right;
	int m_key;
	char m_value[0x14];
	char m_color;
	char m_isnil;
};

struct fn_004c6f38_tree
{
	char m_pad[4];
	fn_004c6f38_node* m_head;
	fn_004c6f38_node* m_nil;
	bool m_multi;
	int m_size;
	void fn_00556fd0(fn_004c6f38_node* x);
	void fn_00558526(fn_004c6f38_node* x);
};

class fn_004c707c_elem;
void fn_004c707c(fn_004c707c_elem* p, const fn_004c707c_elem& v);

// The same map's link-and-rebalance step (<xtree>), called by the insert above.
// MATCH-ONLY: written as a specialization with a hand-written body over its own node layout.
// FUNCTION: STARFLEETOP 0x004c6f38
template<> std::_Tree< int, std::pair<const int, c_tListBox_Base_Colors >, std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::_Kfn, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::iterator std::_Tree< int, std::pair<const int, c_tListBox_Base_Colors >, std::map< int, c_tListBox_Base_Colors, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::_Kfn, std::less<int>, std::allocator< c_tListBox_Base_Colors > >::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type & _V )
{
	fn_004c6f38_tree* t = (fn_004c6f38_tree*)this;
	fn_004c6f38_node*& x = (fn_004c6f38_node*&)_X;
	fn_004c6f38_node*& y = (fn_004c6f38_node*&)_Y;
	fn_004c6f38_node* z = (fn_004c6f38_node*)operator new(sizeof (fn_004c6f38_node));
	z->m_parent = y;
	z->m_color = 0;
	z->m_isnil = 0;
	z->m_left = t->m_nil;
	z->m_right = t->m_nil;
	fn_004c707c((fn_004c707c_elem*)&z->m_key, (const fn_004c707c_elem&)_V);
	++t->m_size;
	if (y == t->m_head || x != t->m_nil || _V.first < y->m_key)
	{
		y->m_left = z;
		if (y == t->m_head)
		{
			t->m_head->m_parent = z;
			t->m_head->m_right = z;
		}
		else if (y == t->m_head->m_left)
			t->m_head->m_left = z;
	}
	else
	{
		y->m_right = z;
		if (y == t->m_head->m_right)
			t->m_head->m_right = z;
	}
	for (x = z; x != t->m_head->m_parent && x->m_parent->m_color == 0; )
		if (x->m_parent == x->m_parent->m_parent->m_left)
		{
			y = x->m_parent->m_parent->m_right;
			if (y->m_color == 0)
			{
				x->m_parent->m_color = 1;
				y->m_color = 1;
				x->m_parent->m_parent->m_color = 0;
				x = x->m_parent->m_parent;
			}
			else
			{
				if (x == x->m_parent->m_right)
				{
					x = x->m_parent;
					t->fn_00556fd0(x);
				}
				x->m_parent->m_color = 1;
				x->m_parent->m_parent->m_color = 0;
				t->fn_00558526(x->m_parent->m_parent);
			}
		}
		else
		{
			y = x->m_parent->m_parent->m_left;
			if (y->m_color == 0)
			{
				x->m_parent->m_color = 1;
				y->m_color = 1;
				x->m_parent->m_parent->m_color = 0;
				x = x->m_parent->m_parent;
			}
			else
			{
				if (x == x->m_parent->m_left)
				{
					x = x->m_parent;
					t->fn_00558526(x);
				}
				x->m_parent->m_color = 1;
				x->m_parent->m_parent->m_color = 0;
				t->fn_00556fd0(x->m_parent->m_parent);
			}
		}
	t->m_head->m_parent->m_color = 1;
	return iterator((_Nodeptr)z);
}
