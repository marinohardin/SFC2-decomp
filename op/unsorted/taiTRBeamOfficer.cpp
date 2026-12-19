#include "unsorted/taiTRBeamOfficer.h"

// MATCH-ONLY: spell out the implicit destructor to emit the deleting destructor.
// The class adds no members. Its destructor at 0x005113be jumps directly to
// tAIWeaponOfficer::~tAIWeaponOfficer (0x00513fc2).
// FUNCTION: STARFLEETOP 0x00511b7c
taiTRBeamOfficer::~taiTRBeamOfficer()
{
}
