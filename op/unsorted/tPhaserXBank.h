//	tPhaserXBank.h: tPhaserXBank, a weapon system, as its creator and its members use it.
// Evidence:  class (RTTI; original file unknown).

#ifndef tPhaserXBank_h
#define tPhaserXBank_h 1

#include "unsorted/tBaseWeapon.h"

class tPhaserXBank : public tBaseWeapon
{
public:
    tPhaserXBank(int param_1, fn_004e1e99_arg* param_2);
    // HYPOTHESIS: the constructor calls these two as tPhaserBank's calls 0x004e20f4 and
    // 0x004e2895; their roles are not known.
    void fn_004e5868();
    // HYPOTHESIS: 0x004e5868 calls the helper at 0x004e20d1, defined with tPhaserBank, on this
    // object; it is probably a shared base-class member whose class is not yet known.
    void fn_004e20d1(const char* name, int a2);
    void fn_004e558a();
    int fn_004e5958(int param_1);
    // HYPOTHESIS: turns a step and a range into damage; 0x004e5958 calls it.
    int fn_004e5c2f(int param_1, int param_2);
    virtual int vfunction101(int param_1, int param_2);
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);
    virtual void vfunction105(int param_1);
    virtual int vfunction133();
    virtual bool vfunction134();
    virtual void vfunction65(char param_1);
    virtual float vfunction74(float param_1, float param_2);
    virtual float vfunction79();
    virtual void vfunction80();
    virtual float vfunction109();
    virtual float vfunction110();
    virtual float vfunction111();
    virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
    virtual float vfunction135(unsigned char param_1);
    virtual int vfunction136(char param_1);
    virtual void vfunction137();
    virtual bool vfunction138();
    virtual float vfunction143(char param_1, unsigned char param_2);
    // Slot 149 (offset 0x250) is the one slot past tBaseWeapon's vftable; 0x004e55e9 calls it
    // with 0, and slot 148 (inherited) is the one 0x004e558a fills.
    // HYPOTHESIS: the recovery time left for one bank, as tPhaserBank's 0x004e2243.
    virtual float vfunction149(int param_1);
    // HYPOTHESIS: slot 116, which tBaseWeapon.h declares as void(); its form here follows
    // tPhaserBank's slot 116 (0x004e2711). Declared last so it does not move the slots above.
    virtual float vfunction116(unsigned char param_1);
    virtual float vfunction118(unsigned char param_1);

    // Offsets 0x04 to 0x14b are tBaseWeapon's members.
    char pad14c[0x470 - 0x14c];
    float field_470[4];
    bool field_480;
    char pad481[0x484 - 0x481];
    // HYPOTHESIS: the number of banks, as tPhaserBank's field_4c4.
    int field_484;
    int field_488;
    bool field_48c;
    char pad48d[0x490 - 0x48d];
    double field_490;
    bool field_498;
    bool field_499;
    char pad49a[0x49c - 0x49a];
    float field_49c;
    bool field_4a0;
};
typedef char tPhaserXBank_size_is_0x4a8[ sizeof( tPhaserXBank ) == 0x4a8 ? 1 : -1 ];

#endif	// tPhaserXBank_h
