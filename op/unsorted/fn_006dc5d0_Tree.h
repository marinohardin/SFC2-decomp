//	fn_006dc5d0_Tree.h: the tree whose range erase unsorted/fn_006DC000.cpp holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dc5d0_Tree_h
#define fn_006dc5d0_Tree_h 1

#include "unsorted/fn_006d2e00_tree.h"

// HYPOTHESIS: as 0x006dc2f0, for the tree 0x006d2e00 erases one element of; the subtree erase is
// 0x006dd900. A second copy of 0x006d31e0.
class fn_006dc5d0_Tree : public fn_006d2e00_tree
{
public:
	iterator fn_006dc5d0( iterator _F, iterator _L );
};

#endif	// fn_006dc5d0_Tree_h
