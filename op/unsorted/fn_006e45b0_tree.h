//	fn_006e45b0_tree.h: the map around the timer table's second tree, shared by fn_006E3000.cpp and
//	fn_006E0000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e45b0_tree_h
#define fn_006e45b0_tree_h 1

#include "unsorted/fn_0060ac82_tree.h"

// HYPOTHESIS: the map around the second tree: its insert calls the same _Insert, FUN_006e45b0,
// whose _Construct (0x006e4860) is that tree's. The insert is expanded in fn_006E3000.cpp.
struct fn_006e45b0_tree : public fn_005d9441_tree
{
	_Pairib insert(const node::value& _V);
	// HYPOTHESIS: the insert(const value_type&) of the map around this tree.
	_Pairib FUN_006e3bc0(const node::value& _V);
};

#endif	// fn_006e45b0_tree_h
