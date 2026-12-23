//	Functions of the page at 0x00634000 with no unit evidence.

#include "Tiger/tFSCookiePart.h"
#include "Tiger/tFSSession.h"
#include "unsorted/tQueue.h"

// FUNCTION: STARFLEETOP 0x00634ea0
tPath tgPath::mCookie( tPath &cookie )
{
	f_44 = cookie;
	return f_44;
}

// HYPOTHESIS: the original's destructor is the template's, in unsorted/tQueue.h; the volume
// list's is specialised here like the queues' destructors.
// HYPOTHESIS: the original also had this definition inline somewhere, as its deleting destructor
// (at 0x00620890, not claimed) has the body expanded.
// FUNCTION: STARFLEETOP 0x00634ef0
tQueueList<tVolume>::~tQueueList()
{
	while ( fHead )
	{
		tQueueListObj	*node = fHead;

		fHead = node->fNext;
		delete node;
	}
}

// HYPOTHESIS: as for the volume list, the original also had this definition inline somewhere, as
// its deleting destructor (at 0x00620900, not claimed) has the body expanded.
// FUNCTION: STARFLEETOP 0x00634f20
tQueueList<tDir>::~tQueueList()
{
	while ( fHead )
	{
		tQueueListObj	*node = fHead;

		fHead = node->fNext;
		delete node;
	}
}

// HYPOTHESIS: as for the volume list, the original also had this definition inline somewhere, as
// its deleting destructor (at 0x00620940, not claimed) has the body expanded.
// FUNCTION: STARFLEETOP 0x00634f50
tQueueList<tPath>::~tQueueList()
{
	while ( fHead )
	{
		tQueueListObj	*node = fHead;

		fHead = node->fNext;
		delete node;
	}
}

// FUNCTION: STARFLEETOP 0x00634f80
twDir::twDir( const tString &name, tVolume volume, tDir parent ): tgDir( name, volume, parent )
{
	mMakeFullPath();
	f_64 = f_24 + f_8c;
}
