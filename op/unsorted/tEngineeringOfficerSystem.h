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
    // HYPOTHESIS: given no class by the symbol table; it reads the same system as the two above.
    char fn_0043b7e8();
    // Takes one off the count of repairs; false when there is none left.
    bool fn_004182a8();
    // HYPOTHESIS: the symbol table gives 0x0043b86a no class. It lies between this class's
    // functions and tHelmOfficerSystem's, and tVariableBtn::vfunction53 (0x004d52b3) calls it on
    // the officer slot 76 of the ship's systems returns, with the button's system.
    bool fn_0043b86a(tIndividualShipSystem *system);
    // HYPOTHESIS: also given no class; tRepairBtn's 0x004d69ed calls it on the same officer
    // and does not use the result, which is true when the system was in the queue.
    bool fn_0043b8c3(tIndividualShipSystem *system);

    // HYPOTHESIS: the number of repairs left; negative until slot 38 first sets it from the
    // damage control rating. field_b4 shows it. tEngineeringPanel's slot 3 (0x0048b92a) enables
    // its control 0x10039 only while it is above 0.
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
