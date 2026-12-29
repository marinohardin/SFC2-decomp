//	Functions of the page at 0x00620000 with no unit evidence.

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "Tiger/tFSSession.h"

// As tDirIterParent::mNext (STARFLEETOP 0x00620ab0) has it expanded inline, the same as the
// volume list's in unsorted/tVolume.cpp.
// HYPOTHESIS: the original's is the template's and was in the header.
template <class tType>
inline tType tQueueList<tType>::next( tType &item )
{
	tQueueListObj	*node;

	if ( *fCurrent->fItem == item )
		node = fCurrent;
	else
	{
		for ( node = fHead; node; node = node->fNext )
			if ( *node->fItem == item )
				break;
	}
	if ( node == 0 )
		throw "Unable to find the requested object";
	if ( node->fNext == 0 )
		return tType( 0 );
	fCurrent = node->fNext;
	return *node->fNext->fItem;
}

// HYPOTHESIS: the original's is the template's, inline in the class like tQueue's node's; it is
// specialised here like the volume list's in unsorted/fn_006205E0.cpp.
inline tQueueList<tDir>::tQueueListObj::~tQueueListObj()
{
	delete fItem;
}

// HYPOTHESIS: the original's add is the template's, as the path list's in unsorted/twVolume_00620DD0.cpp;
// it is specialised here like the queues' push.
// FUNCTION: STARFLEETOP 0x006209c0
void tQueueList<tDir>::add( tDir item )
{
	tQueueListObj	*node = new tQueueListObj( item );

	if ( fHead == 0 )
		fHead = fTail = node;
	else
	{
		fTail->fNext = node;
		fTail = node;
	}
}

// MATCH-ONLY: makes this unit emit the node's deleting destructor, claimed below as the compiler
// writes it; what made the original's copy is not recovered. Not a function of the original.
void fn_emit_tDir_node_dtor( tDir &dir )
{
	new tQueueList<tDir>::tQueueListObj( dir );
}

// FUNCTION: STARFLEETOP 0x00620a80 ??_GtQueueListObj@?$tQueueList@VtDir@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620ab0
tDir tDirIterParent::mNext( tDir dir )
{
	return fDirs.next( dir );
}
