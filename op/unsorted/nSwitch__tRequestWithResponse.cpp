#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// The deleting destructor at 0x0059f77e lies in the game's address range and differs from this
// unit's copy in how it drops the argument of operator delete: it looks like a copy that a
// game unit emitted under the game's compile profile.
// FUNCTION: STARFLEETOP 0x0059f77e
// FUNCTION: STARFLEETOP 0x00716400
nSwitch::tRequestWithResponse::~tRequestWithResponse()
{
}
