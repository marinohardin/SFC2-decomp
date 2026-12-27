//	fn_0067b9f0_tree.h: the tree of the map at 0x00c69280 and its _Insert.
//	Moved from unsorted/fn_00678270.cpp so unsorted/fn_0067B9F0.cpp can define the _Insert.

#ifndef fn_0067b9f0_tree_h
#define fn_0067b9f0_tree_h 1

#include "unsorted/less_ps.h"

typedef fn_00675ec0_map::_Imp fn_006782d0_tree;

// MATCH-ONLY: the tree's out-of-line _Insert by its address. VC6 expands the library's own member
// here even when it is declared as a specialization.
struct fn_0067b9f0_tree : public fn_006782d0_tree
{
	iterator fn_0067b9f0( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
};

#endif	// fn_0067b9f0_tree_h
