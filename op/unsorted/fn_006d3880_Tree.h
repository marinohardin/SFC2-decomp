//	fn_006d3880_Tree.h: the tree whose range erase is 0x006d3880 (unsorted/fn_006D3000.cpp).
// Evidence:  calls (original class unknown)

#ifndef fn_006d3880_Tree_h
#define fn_006d3880_Tree_h 1

#include "unsorted/fn_006d2e00_tree.h"

// HYPOTHESIS: as 0x006d31e0, for the tree 0x006d34a0 erases one element of; the subtree erase is
// 0x006d3dc0 and the second copy 0x006dc510.
class fn_006d3880_Tree : public fn_006d34a0_tree
{
public:
	iterator fn_006d3880( iterator _F, iterator _L );
};

#endif	// fn_006d3880_Tree_h
