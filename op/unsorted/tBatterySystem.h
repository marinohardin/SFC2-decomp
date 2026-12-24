//	tBatterySystem.h: tBatterySystem, the ship's batteries (a repairable ship system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x007993cc; original file unknown.

#ifndef tBatterySystem_h
#define tBatterySystem_h 1

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the constructor's third argument; only the two ints at +4 and +8 are read.
struct fn_004364b6_param3
{
	int field_0;
	int field_4;
	int field_8;
};

class tBatterySystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: four parameters (ret 0x10), as tCloakSystem's; the fourth is unused here.
	tBatterySystem( int param_1, int param_2, fn_004364b6_param3 *param_3, int param_4 );
	virtual ~tBatterySystem();	// 0x004368e4; the deleting form is 0x004368c8
	// slot 81 (0x00438c39, shared with the other systems that return 2).
	virtual int vfunction82();

	// The base ends at +0x80 (its double at +0x48 rounds its size up to 8).
	tValue<long> field_80;
	tMinMaxFloat field_9c;
	int field_c0;
	bool field_c4;
};

// 0xc8 bytes: the members above, rounded up to the class's 8-byte alignment.
typedef char tBatterySystem_size_is_0xc8[ sizeof( tBatterySystem ) == 0xc8 ? 1 : -1 ];

#endif	// tBatterySystem_h
