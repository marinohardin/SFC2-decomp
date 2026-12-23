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

// FUNCTION: STARFLEETOP 0x00620ab0
tDir tDirIterParent::mNext( tDir dir )
{
	return fDirs.next( dir );
}
