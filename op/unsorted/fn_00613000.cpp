// Unit:      unsorted/fn_00613000.cpp
// Functions: 0x00613240 to 0x00613f80, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a std::map tree's Erase(node), as at 0x006786d0: left at +0, right at +8, and the
// nil node at +8 of the tree.
struct fn_006137d0_Node
{
	fn_006137d0_Node* left;
	fn_006137d0_Node* parent;
	fn_006137d0_Node* right;
};

class fn_006137d0_Tree
{
public:
	int field_0;
	int field_4;
	fn_006137d0_Node* field_8;
	void fn_006137d0(fn_006137d0_Node* node);
	fn_006137d0_Node* Nil() { return field_8; }
};

// FUNCTION: STARFLEETOP 0x006137d0
void fn_006137d0_Tree::fn_006137d0(fn_006137d0_Node* node)
{
	for (fn_006137d0_Node* y = node; y != Nil(); node = y) {
		fn_006137d0(y->right);
		y = y->left;
		operator delete(node);
	}
}

#include "unsorted/fn_0060fe80_map.h"
#include "unsorted/fn_0060ff40_map.h"

// The library's _Erase of the maps that 0x0060fe80 and 0x0060ff40 destroy.
// FUNCTION: STARFLEETOP 0x00613810
void fn_0060fe80_map::fn_00613810( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != _Nil; root = next )
	{
		fn_00613810( _Right( next ) );
		next = _Left( next );
		_Freenode( root );
	}
}

// FUNCTION: STARFLEETOP 0x006138b0
void fn_0060ff40_map::fn_006138b0( _Nodeptr root )
{
	for ( _Nodeptr next = root; next != _Nil; root = next )
	{
		fn_006138b0( _Right( next ) );
		next = _Left( next );
		_Freenode( root );
	}
}

#include <new>

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the library allocator construct() instantiation for the string class at 0x0060f640.
// FUNCTION: STARFLEETOP 0x00613e50
void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V )
{
	new ( (void*)_P ) fn_0060f640_str( _V );
}
