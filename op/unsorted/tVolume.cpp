#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "Tiger/tFSSession.h"

// As tVolIterParent::mNext (STARFLEETOP 0x00620720) has it expanded inline. It has no unused
// locals before the throw and the empty return, unlike tQueueList<tPath>::next
// (unsorted/twVolume_00620DD0.cpp).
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

// FUNCTION: STARFLEETOP 0x006205a0
int32u tVolIterParent::mAdd( tVolume volume )
{
	fVolumes.add( volume );
	return 1;
}

// FUNCTION: STARFLEETOP 0x00620720
tVolume tVolIterParent::mNext( tVolume volume )
{
	return fVolumes.next( volume );
}
