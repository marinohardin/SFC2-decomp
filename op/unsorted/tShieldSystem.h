//	tShieldSystem.h: tShieldSystem, a ship's shield system (a repairable ship system).
// Evidence:  class (original file unknown)

#ifndef tShieldSystem_h
#define tShieldSystem_h 1

#include "unsorted/tIndividualShipSystem.h"
struct tShipSystemEntry;
class tShieldSystem : public tRepairableShipSystem
{
public:
    // vftable slot 22
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    // vftable slot 46
    virtual void vfunction47(int value);
    // vftable slot 51
    virtual void vfunction52();
    // vftable slot 53
    virtual void vfunction54(int param_1);
    // vftable slot 61
    virtual void vfunction62();

    // Slots 63..83 are tIndividualShipSystem's (vfunction64..vfunction84) and slots 84..98
    // tRepairableShipSystem's (vfunction85..vfunction99); slot 80 (vfunction81) is called by
    // vfunction62. Slots 99..108 are this class's own.
    // vftable slot 89
    virtual float vfunction90(float param_1, int param_2);
    // vftable slot 99
    virtual float vfunction100();
    virtual void vfunction101();
    virtual void vfunction102();
    virtual void vfunction103();
    virtual void vfunction104();
    virtual void vfunction105();
    // vftable slot 105
    virtual int vfunction106();
    virtual int vfunction107();
    // HYPOTHESIS: vftable slot 107; yes/no, tested against true by tShieldGroup slot 100.
    virtual bool vfunction108();
    // vftable slot 108
    virtual bool vfunction109();

    // HYPOTHESIS: the per-turn update called by the group with the elapsed time, the group's
    // minimum shield level and its four counters.
    void fn_0043ff2d(float param_1, float param_2, int* param_3, int* param_4, int* param_5, int* param_6);
    // HYPOTHESIS: called when the shield goes off line.
    void fn_00440224();
    // HYPOTHESIS: called when the shield comes on line.
    void fn_0044036b();
    tShieldSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag);
    // HYPOTHESIS: a state byte compared with tIndividualShipSystem's byte at +0x45.
    bool field_80;
    // HYPOTHESIS: saved as "fReinforced".
    bool field_81;
    // HYPOTHESIS: a changed flag, set when field_45 and field_80 differ; saved as
    // "fSwitchingOnLineStatus".
    bool field_82;
    char pad83[0x84 - 0x83];
    // HYPOTHESIS: saved as "fSwitchingOnLineTime".
    float field_84;
    // HYPOTHESIS: set when reinforcement switching starts; cleared while reinforced.
    bool field_88;
    char pad89[0x8c - 0x89];
    // HYPOTHESIS: saved as "fSwitchingReinforcedTime".
    float field_8c;
};

#endif
