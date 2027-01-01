#include "unsorted/tMessengerRelayCreator.h"

extern std::string g_00c3a000;

// FUNCTION: STARFLEETOP 0x0060181d
tMessengerRelayCreator::tMessengerRelayCreator()
	: tMetaClientCreator( g_00c3a000 )
{
}

// MATCH-ONLY: the destructor is empty; its 11 bytes are the vtable store and the call to the base
// destructor that VC6 generates around an empty body.
// FUNCTION: STARFLEETOP 0x00601834
// FUNCTION: STARFLEETOP 0x00601850
tMessengerRelayCreator::~tMessengerRelayCreator()
{
}

// HYPOTHESIS: the original returns the new object; the base declares the slot as void.
// FUNCTION: STARFLEETOP 0x0060185b
void tMessengerRelayCreator::vfunction3()
{
    new tMessengerRelayC;
}
