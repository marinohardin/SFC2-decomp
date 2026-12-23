//	Functions of the page at 0x00620000 with no unit evidence.

#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"

// HYPOTHESIS: the original's next is the template's, in unsorted/tQueue.h; it is specialised here
// like the queues' push.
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
