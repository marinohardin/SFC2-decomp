//	tHullGroupSystem.h: tHullGroupSystem, the group of the ship's hull systems.
// Evidence:  RTTI (base tIndividualShipSystem), vftable 0x0079af2c; original file unknown.

#ifndef tHullGroupSystem_h
#define tHullGroupSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: only what 0x004449dc needs is declared: the size it allocates and the constructor.
class tHullGroupSystem : public tIndividualShipSystem
{
public:
    // body at 0x00439cf3: stores the first argument at +0x2c and the second at +0x28.
    // HYPOTHESIS: the argument types, as in tEngineGroupSystem.
    tHullGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
    // 0x00439e55 stores the vftable and jumps to the base's destructor.
    virtual ~tHullGroupSystem();

    // The constructor makes these from the records of param_3 and stores null where there is none.
    tRepairableShipSystem* field_58;
    tRepairableShipSystem* field_5c;
    tRepairableShipSystem* field_60;

    // MATCH-ONLY: the scalar deleting destructor, written out as a member.
    tHullGroupSystem* scalar_deleting_destructor( unsigned char flags );
};

// 0x004449dc allocates 0x68 bytes for it.
typedef char tHullGroupSystem_size_is_0x68[ sizeof( tHullGroupSystem ) == 0x68 ? 1 : -1 ];

#endif	// tHullGroupSystem_h
