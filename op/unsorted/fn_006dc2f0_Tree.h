//	fn_006dc2f0_Tree.h: a tree whose range erase unsorted/fn_006DC000.cpp holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dc2f0_Tree_h
#define fn_006dc2f0_Tree_h 1

#include "unsorted/fn_006dd420_tree.h"

// HYPOTHESIS: the library's range erase of the tree 0x006dd420 erases one element of.
class fn_006dc2f0_Tree : public fn_006dd420_tree
{
public:
	iterator fn_006dc2f0( iterator _F, iterator _L );
};

#endif	// fn_006dc2f0_Tree_h
