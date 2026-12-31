#include <string>
#include "unsorted/tPlayerRelayCCreator.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00600108
void fn_00600108()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00600114
tPlayerRelayCCreator::tPlayerRelayCCreator()
    : tMetaClientCreator("PlayerRelayC")
{
}

// MATCH-ONLY: the class has no members; the destructor body is only the base destructor call (11 bytes, exact)
// FUNCTION: STARFLEETOP 0x00600181
// FUNCTION: STARFLEETOP 0x0060019d
tPlayerRelayCCreator::~tPlayerRelayCCreator()
{
}

// HYPOTHESIS: the original returns the new object (eax is zeroed for a null result); the virtual
// is declared void on tMetaClientCreator and its other derived classes.
// FUNCTION: STARFLEETOP 0x006001a8
void tPlayerRelayCCreator::vfunction3()
{
    new tPlayerRelayC;
}
