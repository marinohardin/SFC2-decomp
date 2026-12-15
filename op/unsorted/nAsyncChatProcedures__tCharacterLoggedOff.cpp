//	unsorted/nAsyncChatProcedures__tCharacterLoggedOff.cpp

#include "unsorted/nAsyncChatProcedures__tCharacterLoggedOff.h"

// MATCH-ONLY: the body is empty on purpose: the destructor 0x005c8142 only sets the vtable and
// calls tAsyncProcedure's destructor, which the compiler emits implicitly. Both addresses verify exact.

// FUNCTION: STARFLEETOP 0x005c8126
// FUNCTION: STARFLEETOP 0x005c8142
nAsyncChatProcedures::tCharacterLoggedOff::~tCharacterLoggedOff()
{
}
