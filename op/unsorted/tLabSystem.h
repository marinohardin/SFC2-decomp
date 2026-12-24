//	tLabSystem.h: tLabSystem, the ship's laboratories (a repairable ship system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079db18; original file unknown.

#ifndef tLabSystem_h
#define tLabSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The vftable overrides slot 81 only, and the constructor stores nothing past the base, so the
// class adds no member. Its scalar deleting destructor (0x00444ce3) is shared with tBridgeSystem
// and tDamageControlSystem; the class's own destructor is the implicit one.
class tLabSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: as tCloakSystem's; the body (0x0044967c, its exception frame set up before
	// 0x00449686) stores the first argument at +0x2c and the second at +0x28, and reads two ints
	// at +4 and +8 of the third.
	tLabSystem(int param_1, int param_2, int* param_3, int param_4);
	// slot 81 (0x00438c39, shared with the other systems that return 2).
	virtual int vfunction82();

	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tLabSystem* scalar_deleting_destructor( unsigned char flags );
};

typedef char tLabSystem_size_is_0x80[ sizeof( tLabSystem ) == 0x80 ? 1 : -1 ];

#endif	// tLabSystem_h
