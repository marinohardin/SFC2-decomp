#include <windows.h>
#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "Tiger/tFSSession.h"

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
