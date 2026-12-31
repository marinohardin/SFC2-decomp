//	tPlasmaLauncher.h: tPlasmaLauncher, the plasma torpedo launcher, a weapon system.
// Evidence:  class (RTTI; original file unknown). vftable 0x007a8d08 (149 slots); constructor
//            0x004e7949 calls tBaseWeapon's (0x004d70eb) and is called from 0x004e9285 with an
//            allocation of 0x4b0 bytes.

#ifndef tPlasmaLauncher_h
#define tPlasmaLauncher_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only the slots the launcher overrides are declared; each signature is read from
// its body (the arguments it takes from the stack and the register it returns in) and is
// checked against tBaseWeapon's declaration of the same slot, since a mismatch would add a
// virtual instead of overriding one.
class tPlasmaLauncher : public tBaseWeapon
{
public:
    // 0x004e7949: (owner ship, a four-integer value); tBaseWeapon takes the first, the second is
    // copied to fWeaponType (the kind, 0 to 7), field_100, field_104 and field_108.
    tPlasmaLauncher(int param_1, fn_004e1e99_arg* param_2);

    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    virtual void vfunction39(float param_1);
    virtual void vfunction65(char param_1);
    virtual float vfunction74(float param_1, float param_2);
    virtual void vfunction80();
    virtual void vfunction105(int param_1);
    virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
    virtual float vfunction118(unsigned char param_1);
    virtual void vfunction124(int param_1);
    virtual void vfunction125(int param_1);
    virtual bool vfunction134();
    virtual int vfunction136(char param_1);
    virtual float vfunction142(char param_1, unsigned char param_2);
    virtual float vfunction143(char param_1, unsigned char param_2);
    virtual int vfunction137();
    // 0x004e83f3 (slot 147, declared by tBaseWeapon) resets the part at 0x148 and fills it with
    // a table of one entry (300.0f); 0x004e88c6, the one slot past the end of tBaseWeapon's
    // vftable, takes a flag byte and a value and returns an int, a count or 0x20, 4 or 8.
    virtual void vfunction148();
    virtual int vfunction149(char param_1, int param_2);

    // 0x004e770a: counts the charges (field_3c, fSecondCharge, fThirdCharge, fFourthCharge) at or
    // above field_38, limited to the bank count vfunction106 gives.
    int fn_004e770a();
    // 0x004e7be1: a jump to tBaseWeapon's slot 80.
    void fn_004e7be1();

    // HYPOTHESIS: slot 149 calls it on this with the float returned by fn_004d786e and its own
    // second argument.
    void fn_004e8c69(float param_1, int param_2);
    // HYPOTHESIS: launches one type 3 torpedo at each entity id field_474 holds.
    void fn_004e8e88(float param_1);
    // HYPOTHESIS: takes the number of torpedoes; 0x004e8e88 calls it before it reads field_474.
    void fn_004e8fe4(int param_1);
    // HYPOTHESIS: launches the torpedo; 0x004e8423 passes it the float fn_004d786e returns.
    void fn_004e917f(float param_1);

    // Offsets 0x04 to 0x46f are tBaseWeapon's members.
    // HYPOTHESIS: a flag, cleared by the constructor.
    bool field_470;
    char pad471[0x474 - 0x471];
    // HYPOTHESIS: the target ids of up to five torpedoes, -1 for none, as 0x004e8e88 reads them.
    int field_474[5];
    float field_488;
    float field_48c;
    char pad490[0x494 - 0x490];
    float field_494;
    float field_498;
    char pad49c[0x4a0 - 0x49c];
    double field_4a0;
    // HYPOTHESIS: a dword 0x004e80b0 tests against 0; the constructor does not set it.
    int field_4a8;
    char pad4ac[0x4b0 - 0x4ac];
};

typedef char tPlasmaLauncher_size_is_0x4b0[ sizeof( tPlasmaLauncher ) == 0x4b0 ? 1 : -1 ];

#endif	// tPlasmaLauncher_h
