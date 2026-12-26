//	fn_00717300_owner.h
//
//	The object 0x00717300 and 0x00717440 read; shared by unsorted/fn_00717000.cpp, which claims
//	them, and unsorted/fn_00599000.cpp.
//
#if !defined( fn_00717300_owner_h )
#define fn_00717300_owner_h

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"

// HYPOTHESIS: an object with a lock at +0x14 and two words after it; its class is not known.
class fn_00717300_owner
{
public:
	int32u fn_00717300() const;
	int32u fn_00717440() const;

	char field_00[0x14];
	mutable tOptex field_14;
	int32u field_28;
	int32u field_2c;
};

#endif
