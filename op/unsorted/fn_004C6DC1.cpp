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
