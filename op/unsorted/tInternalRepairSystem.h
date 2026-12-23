//	tInternalRepairSystem.h: tInternalRepairSystem, the ship's internal repair (a repairable ship
//	system).
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079a2ec; original file unknown.

#ifndef tInternalRepairSystem_h
#define tInternalRepairSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The vftable overrides nothing: every slot holds what tRepairableShipSystem's holds, the scalar
// deleting destructor (0x00444ce3) included, so the class's own destructor is the implicit one.
class tInternalRepairSystem : public tRepairableShipSystem
{
public:
	// HYPOTHESIS: the parameters are tDamageControlSystem's; the body is at 0x00438a95, and
	// tDamageControlGroupSystem's constructor (0x00438b2a) passes both the same four arguments.
	tInternalRepairSystem(int param_1, int param_2, int* param_3, int param_4);
};

// 0x80 bytes: what 0x00438b2a allocates.
typedef char tInternalRepairSystem_size_is_0x80[ sizeof( tInternalRepairSystem ) == 0x80 ? 1 : -1 ];

#endif	// tInternalRepairSystem_h
