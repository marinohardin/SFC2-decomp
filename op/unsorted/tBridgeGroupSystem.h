//	tBridgeGroupSystem.h: tBridgeGroupSystem.
// Evidence:  class (original file unknown)

#ifndef tBridgeGroupSystem_h
#define tBridgeGroupSystem_h 1

#include "unsorted/tIndividualShipSystem.h"
#include "Tiger/tvectormath.h"

class tBridgeGroupSystem : public tIndividualShipSystem
{
public:
    // HYPOTHESIS: (owner, group, entries, number of entries), the owner and group as
    // tBridgeSystem's constructor takes them; an entry is five ints, its kind the fourth.
    tBridgeGroupSystem(int param_1, int param_2, int* param_3, int param_4);
    virtual ~tBridgeGroupSystem();
    virtual int vfunction17();
    // vftable slot 22 (body at 0x00437557).
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    // vftable slot 38 (body at 0x004376c5).
    virtual void vfunction39(float param_1);
    void fn_00437804();
    // HYPOTHESIS: the types; 0x00437804 passes 2 and tests eax.
    int fn_00437b32(int param_1);
    // HYPOTHESIS: the ship is captured; the ID is the ship that takes it.
    void fn_00437db7(long param_1);

    // The f names are the labels slot 22 streams the members under.
    long fNumberOfSubShips;
    long fBridgeCommandType;
    long fBridgeCommandAttitude;
    // HYPOTHESIS: the member's spelling; its label is "fPrimaryAttacker Array", with a space.
    long fPrimaryAttacker_Array[8];
    tPoint3 fTargetPosition;
    unsigned char fIsLosttoAttacker;
    char pad91[0x94 - 0x91];
    // Slot 16 adds fFriendlyBParties * field_a4 / 32 to the base value.
    float fFriendlyBParties;
    // HYPOTHESIS: two 16-bit values; the constructor clears them.
    short field_98;
    short field_9a;
    float fUnFriendlyBParties;
    long fPrimaryAttacker;
    int field_a4;
    double fTurnsTillNextFight;
    // HYPOTHESIS: four member systems; slot 38 adds up what their slot 9 returns.
    tIndividualShipSystem* field_b0;
    tIndividualShipSystem* field_b4;
    tIndividualShipSystem* field_b8;
    tIndividualShipSystem* field_bc;
    // HYPOTHESIS: a strength total; negative until slot 38 works it out.
    float field_c0;
    // HYPOTHESIS: the owner's fleet ID; negative until slot 38 reads it.
    int field_c4;
};

#endif	// tBridgeGroupSystem_h
