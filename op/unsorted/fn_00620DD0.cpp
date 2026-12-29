//	Functions of the page at 0x00620000 with no unit evidence.

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"
#include "Tiger/tFSSession.h"
#include "unsorted/fn_00620cb0_node.h"

// HYPOTHESIS: the original's add is the template's and was in the header; it is defined here, where
// it is instantiated, as no matched code calls the path list's add yet.
// FUNCTION: STARFLEETOP 0x00620be0
template <class tType>
void tQueueList<tType>::add( tType item )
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

// HYPOTHESIS: the original's first is the template's and was in the header, like add.
// FUNCTION: STARFLEETOP 0x00620d10
template <class tType>
tType tQueueList<tType>::first( void )
{
	if ( fHead )
	{
		fCurrent = fHead;
		return *fHead->fItem;
	}
	tType	junk;

	return junk;
}

// Defined here, between the path list's first and next as in the exe.
// FUNCTION: STARFLEETOP 0x00620d80
tPath tPathIterParent::mNext( tPath path )
{
	return fPaths.next( path );
}

// HYPOTHESIS: the original's next is the template's, declared in unsorted/tQueue.h; it is
// specialised here like the queues' push.
// FUNCTION: STARFLEETOP 0x00620dd0
tPath tQueueList<tPath>::next( tPath &item )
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
	{
		tPath	junk;

		throw "Unable to find the requested object";
	}
	if ( node->fNext == 0 )
	{
		tPath	junk;

		return junk;
	}
	fCurrent = node->fNext;
	return *node->fNext->fItem;
}

// MATCH-ONLY: emits the path list's add; after next, which is specialised above.
template class tQueueList<tPath>;

// MATCH-ONLY: the array's cleanup makes this unit emit the original's instance of ~twVolume,
// claimed below as the compiler writes it. Not a function of the original.
void fn_emit_twVolume_dtor()
{
	twVolume	volumes[2];
}

// FUNCTION: STARFLEETOP 0x00620ee0 ??1twVolume@@QAE@XZ
