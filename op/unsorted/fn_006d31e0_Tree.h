//	fn_006d31e0_Tree.h: the tree whose range erase is 0x006d31e0 (unsorted/fn_006D3000.cpp).
// Evidence:  calls (original class unknown)

#ifndef fn_006d31e0_Tree_h
#define fn_006d31e0_Tree_h 1

#include "unsorted/fn_006d2e00_tree.h"

// HYPOTHESIS: the library's range erase of the tree 0x006d2e00 erases one element of, with the
// subtree erase (0x006d3ad0) inlined once.
// MATCH-ONLY: written as a member of a derived class, with that loop spelled out, because the
// original has a second copy (0x006dc5d0) and VC6 emits no unused inline member.
class fn_006d31e0_Tree : public fn_006d2e00_tree
{
public:
	iterator fn_006d31e0( iterator _F, iterator _L );
};

#endif	// fn_006d31e0_Tree_h
