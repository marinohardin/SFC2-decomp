//	tExcessDamageSystem.h: tExcessDamageSystem, the damage no other system takes.
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079d368; original file unknown.

#ifndef tExcessDamageSystem_h
#define tExcessDamageSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: only what 0x004449dc needs is declared: the size it allocates and the constructor.
class tExcessDamageSystem : public tRepairableShipSystem
{
public:
    // body at 0x00444cff: stores the first argument at +0x2c and the second at +0x28.
    // HYPOTHESIS: the argument types, as in tEngineGroupSystem.
    tExcessDamageSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
};

// 0x004449dc allocates 0x80 bytes for it.
typedef char tExcessDamageSystem_size_is_0x80[ sizeof( tExcessDamageSystem ) == 0x80 ? 1 : -1 ];

#endif	// tExcessDamageSystem_h
