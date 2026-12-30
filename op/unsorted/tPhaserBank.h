//	tPhaserBank.h: tPhaserBank, a weapon system, as its creator and its members use it.
// Evidence:  class (RTTI; original file unknown).

#ifndef tPhaserBank_h
#define tPhaserBank_h 1

#include "unsorted/tBaseWeapon.h"

class tPhaserBank : public tBaseWeapon
{
public:
    tPhaserBank(int param_1, fn_004e1e99_arg* param_2);
    void fn_004e20f4();
    void fn_004e2895();
    float fn_004e2aaa(int param_1, char param_2);
    float fn_004e2243(int i);
    // HYPOTHESIS: a test on the bank that returns a bool; 0x004e2542 calls it.
    bool dc_IsPhaserG();
    // HYPOTHESIS: 0x004e28fc calls these two when a bank fires; their roles are not known.
    void fn_004e3b3e(float param_1);
    void fn_004e39c1();
    // HYPOTHESIS: 0x004e2b02 calls 0x004e39c1 or 0x004e340e after the timers, as 0x004e3d9a
    // says, then 0x004e2cfb with the id 0x0042753a returns and 0x004e301e.
    void fn_004e340e();
    void fn_004e2cfb(int param_1);
    void fn_004e301e();
    // HYPOTHESIS: the damage of a shot at the entity with the ID param_1, which 0x004e2cfb puts
    // in the create message; it passes 1 as param_2, whose type and meaning are not known.
    int fn_004e3598(int param_1, int param_2);
    // The damage of a shot of each phaser type, by step and range; 0x004e3598 calls them on the
    // bank, which they do not read.
    int dc_GetPhaser1Damage(int row, int range);
    int dc_GetPhaser2Damage(int row, int range);
    int dc_GetPhaser3Damage(int row, int range);
    int dc_GetPhaser4Damage(int row, int range);
    int dc_GetPhaserG2Damage(int row, int range);
    virtual float vfunction79();
    virtual float vfunction109();
    virtual float vfunction110();
    virtual float vfunction111();
    virtual void vfunction105(int param_1);
    virtual void vfunction102();
    virtual float vfunction74(float param_1, float param_2);
    virtual float vfunction143(char param_1, unsigned char param_2);
    virtual float vfunction135(unsigned char param_1);
    virtual int vfunction136(char param_1);
    // HYPOTHESIS: the slot at offset 0x224, a test 0x004e2b02 makes before counting the
    // recovery timers down. Declared here only to give it that offset after the three above.
    virtual bool vfunction138();
    virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
    virtual float vfunction116(unsigned char param_1);
    virtual float vfunction118(unsigned char param_1);
    virtual void vfunction80();
    virtual void vfunction39(float param_1);
    virtual float vfunction70();
    virtual void vfunction65(char param_1);
    virtual int vfunction133();
    virtual bool vfunction134();
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);

    // Offsets 0x04 to 0x46f are tBaseWeapon's members.
    float field_470[4];
    // HYPOTHESIS: 16 floats; the constructor clears the first four, 0x004e2243 reads every fourth.
    float field_480[16];
    bool field_4c0;
    char pad4c1[0x4c4 - 0x4c1];
    int field_4c4;
    int field_4c8;
    bool field_4cc;
    char pad4cd[0x4d0 - 0x4cd];
    double field_4d0;
    bool field_4d8;
};
typedef char tPhaserBank_size_is_0x4e0[ sizeof( tPhaserBank ) == 0x4e0 ? 1 : -1 ];

#endif	// tPhaserBank_h
