#include <windows.h>
#include "Tiger/tFSCookiePart.h"
#include "unsorted/twIORequest.h"
#include "unsorted/tQueue_twQueueName.h"

extern twIORequestQueueManager	*gAsynchManager;

// FUNCTION: STARFLEETOP 0x00434d95
void tFSCookiePart::mDeactivate( void )
{
	gAsynchManager = new twIORequestQueueManager;
}

// FUNCTION: STARFLEETOP 0x00434dcc ??0twIORequestQueueManager@@QAE@XZ

// HYPOTHESIS: the vftable's slot 5, so probably mDeactivate; that name is on 0x00434d95.
// FUNCTION: STARFLEETOP 0x00434e14
void tFSCookiePart::fn_00434e14( void )
{
	delete gAsynchManager;
}

// FUNCTION: STARFLEETOP 0x00434e2f
// FUNCTION: STARFLEETOP 0x00434e4b
tFSCookiePart::~tFSCookiePart( void )
{
}
