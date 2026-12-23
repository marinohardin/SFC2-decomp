//	tEngineeringOfficerSystem.h: tEngineeringOfficerSystem, the engineering officer.
// Evidence:  class (RTTI; vftable 0x0079b8b0; original file unknown)

#ifndef tEngineeringOfficerSystem_h
#define tEngineeringOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"
#include "unsorted/tValueBase.h"

class tEngineeringOfficerSystem : public tOfficerSystem
{
public:
    tEngineeringOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag);
    virtual void vfunction39(float param_1);
    // HYPOTHESIS: 0x0043b7ba, 0x0043b7d1 and 0x004182a8 are members of this class: they are
    // called on what slot 76 of the ship's system set returns, and the last reads field_b0 and
    // field_b4. The first two hand on to a system of the owner's.
    void fn_0043b7ba();
    void fn_0043b7d1();
    // Takes one off the count of repairs; false when there is none left.
    bool fn_004182a8();
    // HYPOTHESIS: a member of this class: 0x0051a3fa calls it on what slot 76 returns, with the
    // system to repair; a result, if there is one, is not read there.
    void fn_0043b86a(tRepairableShipSystem* pSystem);

    // HYPOTHESIS: the number of repairs left; negative until slot 38 first sets it from the
    // damage control rating. field_b4 shows it.
    int field_b0;
    tMinMaxFloat field_b4;
    // HYPOTHESIS: the level of the system under repair, with its limits.
    tMinMaxFloat field_d8;
    // HYPOTHESIS: the repair rate; 0 while no repair is running.
    float field_fc;
    // HYPOTHESIS: the repair queue, the system under repair first, and its length.
    tRepairableShipSystem* field_100[6];
    int field_118;
    // HYPOTHESIS: a flag; the settings value is stored without a test, so it is not a bool.
    char field_11c;
};

#endif	// tEngineeringOfficerSystem_h
