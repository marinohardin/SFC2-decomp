//	tBaseWeapon.h: tBaseWeapon, the base of the weapon systems, as its subclasses use it.
// Evidence:  class (original file unknown)

#ifndef tBaseWeapon_h
#define tBaseWeapon_h 1

#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2895_field148_type.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"

class tSFCStream;
class fn_004e2b02_ship_type;
class tEntity;
class fn_004d8219_list;

// HYPOTHESIS: the four values the phaser bank constructors (0x004e1e99, 0x004e5325) copy into
// the bank, read as four ints.
struct fn_004e1e99_arg
{
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
};

// HYPOTHESIS: the part at tBaseWeapon offset 0x148; only its method 0x004d7099 is known.
// HYPOTHESIS: the per-bank table vfunction122 fills; only the methods it calls are known.
struct fn_004d77ec_type
{
    unsigned char fn_005da49d();
    void fn_004d6f77(unsigned char param_1, float param_2);
    void fn_004d6f96(unsigned char param_1, float param_2);
    bool fn_004d6fb5(unsigned char param_1, float param_2);
};

// HYPOTHESIS: tBaseWeapon's constructor (0x004d70eb) takes the first constructor argument.
// Its bases (tRepairableShipSystem, tIndividualShipSystem) are in tIndividualShipSystem.h, which
// declares the slots this class does not override.
// HYPOTHESIS: the argument counts and return registers of the virtual slots are read from the
// implementations across the vftables of the weapon classes: the immediate of each `ret N`, and
// whether the result is left in eax, al or st(0). An argument whose type the bodies do not show
// is an int, a return in eax with no further evidence an int. Every slot from 1 on is typed this
// way; slot 22 (offset 0x58) is mStreamOutSystemSpecificData, 0x004d76b3 in tBaseWeapon, and
// slot 23 (offset 0x5c) is 0x00452f40 in tIndividualShipSystem.
class tBaseWeapon : public tRepairableShipSystem
{
public:
    tBaseWeapon(int param_1);
    virtual ~tBaseWeapon();
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    virtual void vfunction51();
    virtual void vfunction52();
    virtual void vfunction53(int param_1);
    virtual void vfunction54(int param_1);
    virtual void vfunction62();
    virtual void vfunction63();
    // HYPOTHESIS: the slot at offset 0x100 sets a mode byte; tPhaserXBank's 0x004e562b reads
    // its argument as a char, and 0x004d813c passes it the byte at +0xfc.
    virtual void vfunction65(char param_1);
    virtual char vfunction66();
    // HYPOTHESIS: the slot at offset 0x114 returns a float that 0x004e23b5 caps its request at.
    virtual float vfunction70();
    // HYPOTHESIS: probably a virtual slot; its vtable index is not established.
    void fn_004d82cd(float *param_1);
    // HYPOTHESIS: member of tBaseWeapon by neighbourhood; it uses no member.
    void fn_004d82e3(float *param_1);
    // HYPOTHESIS: swaps two floats; 0x004d871f.
    void fn_004d871f(float *param_1, float *param_2);
    void fn_004d8732(int *param_1, int *param_2);
    virtual float vfunction74(float param_1, float param_2);
    virtual float vfunction76(float param_1, float param_2);
    virtual void vfunction80();
    virtual float vfunction95();
    virtual void vfunction100();
    // HYPOTHESIS: the slot at offset 0x190 takes a damage value and a target ID and returns
    // the damage; tPhaserXBank's 0x004e5958 calls it when the target passes its test.
    virtual int vfunction101(int param_1, int param_2);
    virtual void vfunction102();
    virtual void vfunction103();
    virtual int vfunction104();
    // HYPOTHESIS: tBaseWeapon's slot 104 (0x004d8747), which 0x004e22f5 calls before its own
    // work.
    virtual void vfunction105(int param_1);
    // HYPOTHESIS: the slot at offset 0x1a4 returns the index of the first bank as a char.
    virtual char vfunction106();
    virtual int vfunction107();
    virtual int vfunction108();
    virtual float vfunction109();
    virtual float vfunction110();
    virtual float vfunction111();
    // HYPOTHESIS: slots 112 to 133 are typed from their implementations; slot 134
    // (offset 0x214) is a test 0x004e25c0 calls; slot 114 (offset 0x1c4) is the one
    // tPhaserBank overrides at 0x004e25c0.
    virtual void vfunction112(float param_1);
    virtual float vfunction113(float param_1, int param_2, int param_3);
    virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
    virtual float vfunction115(float param_1);
    virtual float vfunction116(unsigned char param_1);
    virtual float vfunction117(float param_1);
    virtual float vfunction118(unsigned char param_1);
    virtual float vfunction119();
    virtual float vfunction120(unsigned char param_1);
    virtual int vfunction121();
    virtual void vfunction122(fn_004d77ec_type* param_1, int param_2, int param_3);
    virtual void vfunction123(float* param_1);
    virtual void vfunction124(int param_1);
    virtual void vfunction125(int param_1);
    virtual void vfunction126(float param_1);
    virtual bool vfunction127(int param_1);
    // HYPOTHESIS: appends a pair of shorts to a list of at most six at offset 0x114.
    virtual bool vfunction128(short param_1, short param_2);
    virtual int vfunction129();
    virtual bool vfunction130();
    virtual bool vfunction131(short param_1);
    // HYPOTHESIS: 0x004e28fc tests slot 132 (offset 0x20c) with 0 and reads slot 133
    // (offset 0x210) as a signed status, zero when the weapon may fire.
    virtual bool vfunction132(int param_1);
    virtual int vfunction133();
    virtual bool vfunction134();
    virtual float vfunction135(unsigned char param_1);
    virtual int vfunction136(char param_1);
    virtual void vfunction137();
    virtual bool vfunction138();
    // HYPOTHESIS: slots 139 to 143 are typed from their implementations; slot 103 calls
    // slots 144 and 145 (offsets 0x240 and 0x244).
    virtual void* vfunction139();
    virtual char vfunction140();
    virtual void vfunction141(char param_1);
    virtual float vfunction142(char param_1, unsigned char param_2);
    virtual float vfunction143(char param_1, unsigned char param_2);
    virtual int vfunction144();
    virtual void vfunction145(int param_1);
    virtual int vfunction146();
    virtual void vfunction147();
    // The last slot of the vftable (offset 0x24c); the weapon classes override it.
    virtual void vfunction148();
    // HYPOTHESIS: the two value objects, as in tBatterySystem; the destructor (0x004d73a1)
    // destroys them. slot 139 returns the first one's address.
    tValue<long> field_80;
    tMinMaxFloat field_9c;
    float field_c0;
    // -1 until set; the messages that create a shot carry its low byte.
    int field_c4;
    // The target's bearing from the ship's heading, 0x2000 to the circle: 0x004d8057 stores it and
    // 0x004d7fa3 tests it against the arcs.
    short field_c8;
    char pad_ca[2];
    int field_cc;
    int field_d0;
    // HYPOTHESIS: the names of the members from here on that are not field_xx are read from their
    // use; no symbol gives them. This one is the power one bank asks for: slot 70 (0x004d829b)
    // multiplies it by the banks still to charge, and 0x004d82fb takes it off the power on offer
    // for each bank it charges.
    float fMainWeaponPowerRequest;
    // What one bank may draw in the current step: 0x004d82fb sets it to the request above times a
    // global scale and the step's length.
    float field_d8;
    // HYPOTHESIS: the charges of banks two to four; field_3c is the first bank's and field_38 the
    // full charge. 0x004d867a keeps the four in descending order.
    float fSecondCharge;
    float fThirdCharge;
    float fFourthCharge;
    // HYPOTHESIS: how many banks hold a full charge: 0x004d82fb sets it to 0 to 4 by the last charge
    // that equals field_38, and slot 107 (0x004d76a0) takes it off slot 85's count of working banks.
    int fHolding;
    // HYPOTHESIS: the target's entity id, -1 for none; 0x004d8057 looks it up in the table at
    // 0x008e1090.
    int fTarget;
    // HYPOTHESIS: the index in the ship's table of systems (0x00444eef, 0x00448f70 store it).
    int field_f0;
    float field_f4;
    // HYPOTHESIS: the kind of weapon, -1 until the subclass's constructor sets it: 0 to 7 plasma
    // launchers, 8 to 13 phasers (0x004e20f4 names each), 15 to 17 photon tubes, and so on. The
    // messages that create a shot carry it, and tEntity_Weapon streams a "fWeaponType".
    int fWeaponType;
    char field_fc;
    char pad_fd[3];
    int field_100;
    // One less than the number of banks or tubes: slot 108 returns it plus one, and 0x004ebbd0
    // passes slot 105 a count less one.
    int field_104;
    // The constructors copy it from their argument (50 for a phaser 1, 600 for a plasma R); no read
    // of it is known.
    int field_108;
    // HYPOTHESIS: the type of torpedo loaded, which can be smaller than the launcher's own type:
    // slot 125 sets it, and tPlasmaLauncher's 0x004e80b0 refuses one "Larger than" the launcher.
    int fProjectileType;
    char field_110;
    char pad_111[3];
    int field_114;
    short field_118[6][2];
    // HYPOTHESIS: the number of firing arcs in field_118, at most six; slot 128 appends one.
    int fNumofArcs;
    // HYPOTHESIS: the middle of the firing arcs, in field_c8's units: slot 127 sets it with each
    // arc, and 0x004d786e returns field_c8's angle from it.
    short fCenterLine;
    char pad_136[0x12];
    // HYPOTHESIS: a part at offset 0x148 whose method 0x004d7099 takes a float.
    fn_004e2895_field148_type field_148;
    // HYPOTHESIS: adds a per-type amount (fWeaponType is the type) to field_cc.
    void fn_004d74f6();
    bool fn_004d76f8();
    // HYPOTHESIS: a status that 0x004e28fc compares with 0x200 (ready) before each shot.
    int fn_004d87e3(int param_1);
    // HYPOTHESIS: a float that 0x004e28fc passes to 0x004e3b3e when a bank fires.
    float fn_004d786e();
    // HYPOTHESIS: looks a name up and hands the id to slot 18; tPhaserBank's 0x004e20f4 and
    // tPhaserXBank's 0x004e5868 call it.
    void fn_004e20d1(const char* name, int a2);
};

#endif // tBaseWeapon_h
