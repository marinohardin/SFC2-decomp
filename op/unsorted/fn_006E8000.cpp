// Unit:      unsorted/fn_006E8000.cpp
// Functions: 0x006e8090 to 0x006e8fb0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006e4ef0_tree.h"

// Frees a subtree without rebalancing: the library's _Erase for the tree of 0x006e4ef0.
// HYPOTHESIS: not exact: in the string's expanded _Tidy the original keeps the count byte in cl and
// steps eax back to it; here the byte is in al and ecx holds its address. Destroying the string by
// its destructor, std::_Destroy or the allocator gives the same code.
// FUNCTION: STARFLEETOP 0x006e8490
void fn_006e4ef0_tree::fn_006e8490( node *root )
{
	for( node *y = root; y != mNil; root = y )
	{
		fn_006e8490( _Right( y ) );
		y = _Left( y );
		std::_Destroy( (std::string *)( root + 1 ) );
		_Freenode( root );
	}
}

// HYPOTHESIS: the library's _Buynode for the same tree: only the node's layout ties it to it.
// FUNCTION: STARFLEETOP 0x006e8500
fn_006e8520_node *fn_006e4ef0_tree::fn_006e8500( fn_006e8520_node *parent, char color )
{
	fn_006e8520_node *n = (fn_006e8520_node *)operator new( sizeof( fn_006e8520_node ) );
	n->_Parent = parent;
	n->_Color = color;
	n->_Isnil = 0;
	return n;
}

// FUNCTION: STARFLEETOP 0x006e8520
void fn_006e8520_owner::fn_006e8520()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006e8520_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006e8520_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}
