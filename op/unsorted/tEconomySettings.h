//	unsorted/tEconomySettings.h
//
//	tEconomySettings, the economy server's settings. Its functions are in
//	unsorted/tEconomySettings.cpp.
//
//	Name from the exe's RTTI (.?AVtEconomySettings@@). The constructor is 0x005a8291, the
//	scalar deleting destructor 0x005a8315 and the destructor 0x005a8331. tEconomyRelayS holds
//	one at +0xd8.

#if !defined( tEconomySettings_h )
#define tEconomySettings_h

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"

class tEconomySettings
{
public:
	tEconomySettings();
	virtual ~tEconomySettings();

protected:
	// +0x04: the destructor enters and leaves it; the constructor builds it with a spin count of
	// 4000. The member's name is not recovered.
	tOptex	m04;
	// +0x18 to +0x30: the constructor (0x005a8291) sets them to 1, 20, 0, 4, 1, 3 and 10.
	// HYPOTHESIS: their types; only the constructor shows them.
	int32	field_18;
	int32	field_1c;
	int32	field_20;
	int32	field_24;
	int32	field_28;
	int32	field_2c;
	int32	field_30;
	// +0x34 to +0x68: the constructor sets each to 0.1f (0x3dcccccd) in its initializer list,
	// before it stores the vftable, so they are separate members and not an array.
	float	field_34;
	float	field_38;
	float	field_3c;
	float	field_40;
	float	field_44;
	float	field_48;
	float	field_4c;
	float	field_50;
	float	field_54;
	float	field_58;
	float	field_5c;
	float	field_60;
	float	field_64;
	float	field_68;
};

// The size, 0x6c, is what tEconomyRelayS leaves between +0xd8 and its next member at +0x144.
typedef char tEconomySettings_size_is_0x6c[ sizeof( tEconomySettings ) == 0x6c ? 1 : -1 ];

#endif
