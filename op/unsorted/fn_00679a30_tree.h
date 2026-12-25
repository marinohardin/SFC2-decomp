//	fn_00679a30_tree.h: the tree whose destructor is STARFLEETOP 0x00679a30.

#ifndef fn_00679a30_tree_h
#define fn_00679a30_tree_h 1

#include "unsorted/fn_00678ea0_tree.h"

// The library's tree destructor for the tree of unsorted/fn_00678ea0_tree.h, as a member of its own.
struct fn_00679a30_tree : public fn_00678ea0_tree
{
	void fn_00679a30();
	void fn_eraseAll( iterator first, iterator last );
};

#endif	// fn_00679a30_tree_h
