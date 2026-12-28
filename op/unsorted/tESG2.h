//	tESG2.h: tESG2, the ESG weapon system, as other units use it.
// Evidence:  class (RTTI; original file unknown)

#ifndef tESG2_h
#define tESG2_h 1

#include "unsorted/tBaseWeapon.h"

class tEntityShip;

// tESG2 derives from tBaseWeapon (RTTI; the constructor 0x004dc297 calls tBaseWeapon's
// 0x004d70eb and the destructor 0x004dc39e calls ~tBaseWeapon 0x004d73a1); tShipSystemsExt's
// 0x0044cb6f casts a weapon to it with dynamic_cast.
// The virtuals follow the vftable 0x007a6db0 (157 slots; slot N is vfunctionN, the destructor
// slot 1): the overrides keep tBaseWeapon's signatures, and the nine slots past the end of
// tBaseWeapon's vftable (149 to 157) are typed from their bodies (the immediate of each `ret N`,
// the register the result is left in, and how the arguments are read). Slots 116 and 118 hold
// one body, 0x004dc9a9; slot 142 holds 0x004dc7da, the body the symbol table gives tAntiDroneRack.
// The members from 0x470 on are the constructor's (four entries of six arrays, set in one loop)
// and the stream function's 0x004dc47e; their names are offsets.
class tESG2 : public tBaseWeapon
{
public:
    // 0x004dc297: (owner, a four-integer value), as tPlasmaLauncher's.
    tESG2(int param_1, fn_004e1e99_arg* param_2);
    virtual ~tESG2();
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);	// 0x004dc47e
    virtual void vfunction39(float param_1);	// 0x004dcf2c
    virtual void vfunction63();	// 0x004dc479
    virtual float vfunction70();	// 0x004dc759
    virtual float vfunction74(float param_1, float param_2);	// 0x004dc6cc
    virtual void vfunction80();	// 0x004dc8b4
    virtual void vfunction102();	// 0x004dc3e2
    virtual void vfunction105(int param_1);	// 0x004dc6b5
    virtual float vfunction114(unsigned char param_1, int param_2, int param_3);	// 0x004dc8d0
    virtual float vfunction116(unsigned char param_1);	// 0x004dc9a9
    virtual float vfunction118(unsigned char param_1);	// 0x004dc9a9, the same body
    virtual bool vfunction134();	// 0x004dd1e5
    virtual float vfunction135(unsigned char param_1);	// 0x004dc834
    virtual int vfunction136(char param_1);	// 0x004dcb48
    virtual float vfunction142(char param_1, unsigned char param_2);	// 0x004dc7da
    virtual float vfunction143(char param_1, unsigned char param_2);	// 0x004dc7e3
    virtual void vfunction148();	// 0x004dcaca
    // HYPOTHESIS: the argument types of 149 and 157 (149 passes its int to 0x004dcdde and tests
    // its byte; 157 reads its third argument as a pointer to an int it adds to).
    virtual int vfunction149(int param_1, char param_2);	// 0x004dccce
    virtual int vfunction150();	// 0x004dca50: 0 to 5 from the high bits of field_fc
    virtual int vfunction151();	// 0x004dc9bc: 0 to 3 from the low bits of field_fc
    virtual void vfunction152(int param_1);	// 0x004dca7d: sets the high bits of field_fc
    virtual void vfunction153(int param_1);	// 0x004dca0e: sets the low bits of field_fc
    virtual float vfunction154();	// 0x004dc23e
    virtual float vfunction155();	// 0x004dc200
    virtual int vfunction156();	// 0x004dd30d
    virtual int vfunction157(int param_1, int param_2, int* param_3);	// 0x004dd352

    // HYPOTHESIS: the entry's entity (field_470) is removed when it is still of kind 0xb.
    void fn_004dc24e(int aIndex);
    void fn_004dc62d();
    void fn_004dc734();
    int fn_004dc9df();
    // Returns the damage the new field holds, 0 when there is no power for one.
    int fn_004dcdde(int param_1, int param_2);
    void fn_004dd269();
    void fn_004dd3cb(int aIndex);
    // HYPOTHESIS: the return type; 0x004dda82 ignores the result.
    void fn_004dd451(tEntityShip* param_1, tEntity* param_2, float param_3, float param_4, int* param_5);
    // HYPOTHESIS: the return and argument types, from the call in 0x004dd3cb.
    int fn_004dda82(int param_1, float param_2);
    // HYPOTHESIS: a count 0x0044cb6f sums over the ship's ESGs.
    int fn_004dd414();
    void fn_004dd438(float param_1);

    // Offsets 0x04 to 0x46f are tBaseWeapon's members.
    int field_470[4];	// entity IDs, -1 when empty
    float field_480[4];
    float field_490[4];
    int field_4a0[4];
    int field_4b0[4];
    char field_4c0;
    char pad4c1[3];
    int field_4c4;
    int field_4c8;
    char field_4cc;
    char pad4cd[3];
    float field_4d0[4];
    float field_4e0;
    char pad4e4[4];
    double field_4e8;
    char field_4f0;
    char field_4f1;
    char pad4f2[2];
    float field_4f4[4];	// filled by vfunction148 from slot 154
    char pad504[0x508 - 0x504];
};

typedef char tESG2_size_is_0x508[ sizeof( tESG2 ) == 0x508 ? 1 : -1 ];

#endif // tESG2_h
