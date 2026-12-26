//	tPathIterParent.cpp: functions of tPathIterParent. The original file is not known.

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"

#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x00620b70
int32u tPathIterParent::mAdd( tPath path )
{
	fPaths.add( path );
	return 1;
}

#include "unsorted/fn_00620cb0_node.h"














// MATCH-ONLY: makes this unit emit the node's deleting destructor, claimed below as the compiler
// writes it; what made the original's copy is not recovered. Not a function of the original.
void fn_emit_tPath_node_dtor( tPath &path )
{
	new tQueueList<tPath>::tQueueListObj( path );
}

// FUNCTION: STARFLEETOP 0x00620cb0 ??_GtQueueListObj@?$tQueueList@VtPath@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620cf0
tPath tPathIterParent::mFirst( void )
{
	return fPaths.first();
}
