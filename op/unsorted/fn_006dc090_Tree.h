//	fn_006dc090_Tree.h: the tree whose map's insert (0x006dc090) stands in unsorted/fn_006DC000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dc090_Tree_h
#define fn_006dc090_Tree_h 1

#include "unsorted/fn_0060ac82_tree.h"

// HYPOTHESIS: the timer table's tree with the insert of the map around it; its _Insert is
// 0x006e4360.
class fn_006dc090_Tree : public fn_0060ac82_tree
{
public:
	_Pairib insert( const node::value& _V );
	_Pairib fn_006dc090( const node::value& _V );
};

#endif	// fn_006dc090_Tree_h
