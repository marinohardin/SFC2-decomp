// Unit:      unsorted/tNetMsg_kCreateShipFromSpec_004598D4.cpp
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the stream's inline destructor, for this unit's unwind states (sfcstreams.h).
#define SFCSTREAM_INLINE_DESTRUCTOR
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"
#include <string.h>

// FUNCTION: STARFLEETOP 0x004598d4
tNetMsg_kCreateShipFromSpec::tNetMsg_kCreateShipFromSpec(const tNetMsg_kCreateShipFromSpec &aOther)
	: field_0x24((unsigned char *)field_0x74 + 0x20, 0x1e0), field_0x40(0), field_0x41(0),
	  field_0x44(0), field_0x48(0)
{
	fn_0045993d(aOther);
}

// FUNCTION: STARFLEETOP 0x0045993d
tNetMsg_kCreateShipFromSpec &tNetMsg_kCreateShipFromSpec::fn_0045993d(const tNetMsg_kCreateShipFromSpec &aOther)
{
	if (this != &aOther)
	{
		field_0x4 = aOther.field_0x4;
		field_0x10 = aOther.field_0x10;
		field_0x1c = aOther.field_0x1c;
		field_0x20 = aOther.field_0x20;
		field_0x24.fn_0040d867(aOther.field_0x24.mGetReadPtr(), aOther.field_0x24.mGetReadSize(), 0);
		field_0x40 = aOther.field_0x40;
		field_0x41 = aOther.field_0x41;
		field_0x44 = aOther.field_0x44;
		field_0x48 = aOther.field_0x48;
		field_0x4c = aOther.field_0x4c;
		field_0x274 = aOther.field_0x274;
		field_0x27c = aOther.field_0x27c;
		memcpy(field_0x74, aOther.field_0x74, 0x20);
		memcpy(field_0x74 + 0x20, aOther.field_0x74 + 0x20, 0x1e0);
	}
	return *this;
}
