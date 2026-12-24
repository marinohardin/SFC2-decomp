// Unit:      unsorted/fn_00459000.cpp
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the stream's inline destructor, for this unit's unwind states (sfcstreams.h).
#define SFCSTREAM_INLINE_DESTRUCTOR
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"

// FUNCTION: STARFLEETOP 0x004598d4
tNetMsg_kCreateShipFromSpec::tNetMsg_kCreateShipFromSpec(const tNetMsg_kCreateShipFromSpec &aOther)
	: field_0x24((unsigned char *)field_0x74 + 0x20, 0x1e0), field_0x40(0), field_0x41(0),
	  field_0x44(0), field_0x48(0)
{
	fn_0045993d(aOther);
}
