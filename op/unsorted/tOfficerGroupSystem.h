//	tOfficerGroupSystem.h: tOfficerGroupSystem, the group of the ship's officers.
// Evidence:  RTTI (base tIndividualShipSystem), vftable 0x0079b5a4; original file unknown.

#ifndef tOfficerGroupSystem_h
#define tOfficerGroupSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: only what 0x004449dc needs is declared: the size it allocates and the constructor.
class tOfficerGroupSystem : public tIndividualShipSystem
{
public:
    // body at 0x0043a591: stores the first argument at +0x2c and the second at +0x28.
    // HYPOTHESIS: the argument types, as in tEngineGroupSystem.
    tOfficerGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);

    // The constructor makes these from the records of param_3 and stores null where there is none.
    tRepairableShipSystem* field_58;
    tRepairableShipSystem* field_5c;
    tRepairableShipSystem* field_60;
    tRepairableShipSystem* field_64;
    tRepairableShipSystem* field_68;
    tRepairableShipSystem* field_6c;
    tRepairableShipSystem* field_70;
};

// 0x004449dc allocates 0x78 bytes for it.
typedef char tOfficerGroupSystem_size_is_0x78[ sizeof( tOfficerGroupSystem ) == 0x78 ? 1 : -1 ];

#endif	// tOfficerGroupSystem_h
