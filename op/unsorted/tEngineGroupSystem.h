//	tEngineGroupSystem.h: tEngineGroupSystem, the group of the ship's engines.
// Evidence:  RTTI (base tIndividualShipSystem), vftable 0x0079aa94; original file unknown.

#ifndef tEngineGroupSystem_h
#define tEngineGroupSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// The three kinds of engine tEngineGroupSystem's constructor makes, 0x80 bytes each, so they add
// no member to tRepairableShipSystem. Each constructor takes the owning ship, the group, the
// engine's record of five ints and a value that is 1 here.
// HYPOTHESIS: the argument types, as in tShieldSystem; the vftables' overrides are not declared.
class tWarpEngine : public tRepairableShipSystem
{
public:
    // body at 0x00439160
    tWarpEngine(fn_owner_type* param_1, tIndividualShipSystem* param_2, int* param_3, int param_4);
};

class tImpulseEngine : public tRepairableShipSystem
{
public:
    // body at 0x00439207
    tImpulseEngine(fn_owner_type* param_1, tIndividualShipSystem* param_2, int* param_3, int param_4);
};

class tAPRSystem : public tRepairableShipSystem
{
public:
    // body at 0x004392a4
    tAPRSystem(fn_owner_type* param_1, tIndividualShipSystem* param_2, int* param_3, int param_4);
};

// The vftable (87 slots) overrides slots 16 and 38, fills slot 81 with the shared 0x004392a0
// (returns 1) and adds slots 84 to 86.
class tEngineGroupSystem : public tIndividualShipSystem
{
public:
    // body at 0x0043933f (ret 0x10): stores the first argument at +0x2c and the second at +0x28,
    // then walks param_4 records of five ints from param_3 on, whose fourth int is the kind of
    // engine to create (0x49 to 0x4d, in the order of field_58 to field_68).
    // HYPOTHESIS: the argument types, as in tHullSystem.
    tEngineGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
    // body at 0x0043954a; scalar deleting destructor 0x0043952e.
    virtual ~tEngineGroupSystem();
    // slot 16 (0x00439588): combines slot 16 of the five engines into an int.
    virtual int vfunction17();
    // slot 38 (0x00439633): adds its argument, the elapsed time, to field_50.
    virtual void vfunction39(float param_1);
    // slot 81 (0x004392a0, shared with the other classes that return 1).
    virtual int vfunction82();
    // slots 84 and 85 (0x004398d1, 0x00439a0b): sum slots 9 and 10 of the five engines, the first
    // three doubled while field_78 is set; never below 0.
    virtual float vfunction85();
    virtual float vfunction86();
    // slot 86 (0x00439988): as slot 84, for the first three engines only.
    virtual float vfunction87();

    // HYPOTHESIS: members by their place between the destructor and slot 86 and by the offsets they
    // use. 0x00439555 returns field_58, field_5c, field_60, field_68 or field_64 for 0 to 4, else
    // null; 0x00439718 sets field_78 and field_70, and 0x00439779 clears field_78; 0x004397ec asks
    // the first three engines for slot 9 and calls their slot 52.
    tRepairableShipSystem* fn_00439555(int param_1);
    void fn_00439718();
    void fn_00439779();
    void fn_004397ec();

    // The constructor makes a tWarpEngine (0x00439160) for each of the first three, a
    // tImpulseEngine (0x00439207) and a tAPRSystem (0x004392a4), all 0x80 bytes and all on
    // tRepairableShipSystem; a pointer stays null when the records name no such engine.
    tRepairableShipSystem* field_58;
    tRepairableShipSystem* field_5c;
    tRepairableShipSystem* field_60;
    tRepairableShipSystem* field_64;
    tRepairableShipSystem* field_68;
    // A time: 0x00439718 stores the double at 0x0090bef0 plus 0.5, and slot 38 compares the two.
    double field_70;
    bool field_78;
    // HYPOTHESIS: a flag slot 38 sets the first time it reports the engines' power.
    bool field_79;
};

// 0x004449e6 allocates 0x80 bytes for it.
typedef char tEngineGroupSystem_size_is_0x80[ sizeof( tEngineGroupSystem ) == 0x80 ? 1 : -1 ];

#endif	// tEngineGroupSystem_h
