//	tDamageControlSystem.h: tDamageControlSystem, a damage control station (a repairable ship
//	system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079a15c; original file unknown.

#ifndef tDamageControlSystem_h
#define tDamageControlSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The vftable overrides slots 38, 73 and 81. Its scalar deleting destructor (0x00444ce3) is
// shared with tBridgeSystem and tLabSystem, so the class's own destructor is the implicit one.
class tDamageControlSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: as tCloakSystem's; the body (0x004389ec, its exception frame set up before
	// 0x004389f6) stores the first argument at +0x2c and the second at +0x28, and reads two ints
	// at +4 and +8 of the third.
	tDamageControlSystem(int param_1, int param_2, int param_3, int param_4);
	// slot 38 (0x00438de6)
	virtual void vfunction39(float param_1);
	// slot 73 (0x004390fa): calls slot 72 with 1.0 and its second argument when that is
	// positive, and returns its first.
	virtual float vfunction74(float param_1, float param_2);
	// slot 81 (0x00438c39, shared with the other systems that return 2).
	virtual int vfunction82();

	// HYPOTHESIS: the types; the constructor clears two bytes and an int.
	bool field_80;
	bool field_81;
	int field_84;
};

// HYPOTHESIS: 0x88 bytes, from the members the constructor clears.
typedef char tDamageControlSystem_size_is_0x88[ sizeof( tDamageControlSystem ) == 0x88 ? 1 : -1 ];

#endif	// tDamageControlSystem_h
