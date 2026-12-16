//	unsorted/tEconomySettings.h
//
//	tEconomySettings, the economy server's settings, a member of tEconomyRelayS at +0xd8. Its
//	functions are in unsorted/tEconomySettings.cpp.
//
//	Name from the exe's RTTI (.?AVtEconomySettings@@); the vtable is at 0x007b3c08. The
//	constructor is 0x005a8291, the destructor 0x005a8331. The size, 0x6c, is the class
//	recovery's and what tEconomyRelayS leaves between this member and the next (+0xd8 to +0x144).

#if !defined( tEconomySettings_h )
#define tEconomySettings_h

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"

class tEconomySettings
{
public:
	tEconomySettings();						// STARFLEETOP 0x005a8291
	virtual ~tEconomySettings();			// STARFLEETOP 0x005a8331

protected:
	// +0x04: the constructor builds it with the spin count 4000; the destructor enters and
	// leaves it.
	tOptex	m04;
	// +0x18 to +0x30: set by the constructor to 1, 20, 0, 4, 1, 3 and 10.
	// HYPOTHESIS: 32-bit integers; only the constructor's stores show them.
	int32	field_18;
	int32	field_1c;
	int32	field_20;
	int32	field_24;
	int32	field_28;
	int32	field_2c;
	int32	field_30;
	// +0x34 to +0x68: each set to 0.1f (0x3dcccccd) by the constructor.
	// HYPOTHESIS: floats; only the constructor's stores show them.
	float	field_34[14];
};

typedef char tEconomySettings_size_is_0x6c[sizeof(tEconomySettings) == 0x6c ? 1 : -1];

#endif
