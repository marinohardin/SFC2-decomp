//	fn_006dcc50_Tree.h: the tree whose range erase unsorted/fn_006DC000.cpp holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dcc50_Tree_h
#define fn_006dcc50_Tree_h 1

#include <set>

#include "unsorted/fn_006dbd80_Value.h"

typedef std::set<fn_006dbd80_Value>::_Imp fn_006dc870_tree;

// HYPOTHESIS: as 0x006dc2f0, for the tree 0x006dc870 erases one element of; the subtree erase is
// 0x006dd940.
class fn_006dcc50_Tree : public fn_006dc870_tree
{
public:
	iterator fn_006dcc50( iterator _F, iterator _L );
	// MATCH-ONLY: the library's clear, over the range erase the original calls.
	void clear() { fn_006dcc50( begin(), end() ); }
};

#endif	// fn_006dcc50_Tree_h
