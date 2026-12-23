//	tArmorSystem.h: tArmorSystem, the armour of a ship.
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079d1d8; original file unknown.

#ifndef tArmorSystem_h
#define tArmorSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: only what 0x004449dc needs is declared: the size it allocates and the constructor.
class tArmorSystem : public tRepairableShipSystem
{
public:
    // body at 0x00444c4b: stores the first argument at +0x2c and the second at +0x28.
    // HYPOTHESIS: the argument types, as in tEngineGroupSystem.
    tArmorSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
};

// 0x004449dc allocates 0x80 bytes for it.
typedef char tArmorSystem_size_is_0x80[ sizeof( tArmorSystem ) == 0x80 ? 1 : -1 ];

#endif	// tArmorSystem_h
