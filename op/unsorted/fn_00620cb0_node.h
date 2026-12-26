//	fn_00620cb0_node.h: the destructor of the path list's node, expanded in 0x00620cb0.
// Evidence:  calls (original file unknown)

#ifndef fn_00620cb0_node_h
#define fn_00620cb0_node_h 1

#include "Tiger/tFSSession.h"

// HYPOTHESIS: the original's is the template's, inline in the class like tQueue's node's; it is
// specialised here like the directory list's in unsorted/fn_006209C0.cpp.
inline tQueueList<tPath>::tQueueListObj::~tQueueListObj()
{
	// MATCH-ONLY: delete written out; the original calls the destructor directly, where VC6 makes
	// `delete fItem` a virtual call.
	tPath	*item = fItem;

	if ( item )
	{
		item->tPath::~tPath();
		::operator delete( item );
	}
}

#endif // fn_00620cb0_node_h
