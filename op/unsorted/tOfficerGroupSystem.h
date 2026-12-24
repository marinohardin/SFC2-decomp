//	tOfficerGroupSystem.h: tOfficerGroupSystem, the group of the ship's officers.
// Evidence:  RTTI (base tIndividualShipSystem), vftable 0x0079b5a4; original file unknown.

#ifndef tOfficerGroupSystem_h
#define tOfficerGroupSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

class tOfficerSystem;

// HYPOTHESIS: only the constructor, slots 38 and 39 and the members are declared.
class tOfficerGroupSystem : public tIndividualShipSystem
{
public:
    // body at 0x0043a591: stores the first argument at +0x2c and the second at +0x28.
    // HYPOTHESIS: the argument types, as in tEngineGroupSystem.
    tOfficerGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);

    // body at 0x0043a8f0; scalar deleting destructor 0x0043a8d4.
    virtual ~tOfficerGroupSystem();

    virtual void vfunction39(float param_1);
    virtual void vfunction40(float param_1);

    // The seven officer systems. The constructor makes them from the records of param_3 and
    // leaves null where there is none.
    tOfficerSystem* field_58;	// tEngineeringOfficerSystem
    tOfficerSystem* field_5c;	// tScienceOfficerSystem
    tOfficerSystem* field_60;	// tSecurityOfficerSystem
    tOfficerSystem* field_64;	// tWeaponsOfficerSystem
    tOfficerSystem* field_68;	// tHelmOfficerSystem
    tOfficerSystem* field_6c;	// tCommunicationsOfficerSystem
    tOfficerSystem* field_70;	// tCaptainOfficerSystem
};

// 0x004449dc allocates 0x78 bytes for it.
typedef char tOfficerGroupSystem_size_is_0x78[ sizeof( tOfficerGroupSystem ) == 0x78 ? 1 : -1 ];

#endif	// tOfficerGroupSystem_h
