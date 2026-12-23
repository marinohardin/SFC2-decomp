//	tBaseWeapon.h: tBaseWeapon, the base of the weapon systems, as its subclasses use it.
// Evidence:  class (original file unknown)

#ifndef tBaseWeapon_h
#define tBaseWeapon_h 1

#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2895_field148_type.h"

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
// Its bases (tRepairableShipSystem, tIndividualShipSystem, tListMember) are declared only
// inside game/unsorted/tCloakSystem.cpp, so they are not repeated here.
// HYPOTHESIS: the argument counts and return registers of the virtual slots are read from the
// implementations across the vftables of the weapon classes: the immediate of each `ret N`, and
// whether the result is left in eax, al or st(0). An argument whose type the bodies do not show
// is an int, a return in eax with no further evidence an int. Every slot from 1 on is typed this
// way; slot 22 (offset 0x58) is mStreamOutSystemSpecificData, 0x004d76b3 in tBaseWeapon, and
// slot 23 (offset 0x5c) is 0x00452f40 in tIndividualShipSystem.
class tBaseWeapon
{
public:
    tBaseWeapon(int param_1);
    virtual ~tBaseWeapon();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual int vfunction4();
    virtual int vfunction5();
    virtual void vfunction6(int param_1);
    virtual void vfunction7(int param_1);
    virtual void vfunction8();
    virtual int vfunction9();
    // HYPOTHESIS: the slot at offset 0x24 returns the number of banks 0x004e58ec walks.
    virtual int vfunction10();
    // HYPOTHESIS: the slot at offset 0x28 returns the number of banks 0x004e230c walks.
    virtual int vfunction11();
    virtual void vfunction12(int param_1);
    virtual int vfunction13();
    virtual bool vfunction14();
    virtual bool vfunction15();
    virtual int vfunction16();
    virtual int vfunction17();
    // HYPOTHESIS: the slot at offset 0x44 takes the value 0x00453c60 returns.
    virtual void vfunction18(int param_1);
    virtual void vfunction19(int param_1);
    virtual void vfunction20(int param_1, int param_2);
    virtual void vfunction21(int param_1, int param_2);
    virtual unsigned vfunction22(tSFCStream &s, unsigned aFlags, unsigned mode);
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);
    virtual unsigned vfunction24(tSFCStream &s, unsigned aFlags, unsigned mode);
    // HYPOTHESIS: the slots from 25 on are typed from their implementations; 0x004e20f4 calls
    // those at offsets 0xd8, 0xe0, 0x100, 0x108 and 0x110.
    virtual bool vfunction25();
    virtual bool vfunction26();
    // HYPOTHESIS: the slot at offset 0x68 is a test tShipSystemsExt's 0x0044c9bb compares with true.
    virtual bool vfunction27();
    // HYPOTHESIS: the slot at offset 0x6c is a test tShipSystemsExt's 0x0044cab9 compares with true.
    virtual bool vfunction28();
    virtual bool vfunction29();
    virtual bool vfunction30();
    virtual bool vfunction31();
    virtual bool vfunction32();
    // HYPOTHESIS: the slot at offset 0x80 returns the ship that owns the system.
    virtual fn_004e2b02_ship_type* vfunction33();
    // HYPOTHESIS: the slot at offset 0x84 returns the system's target; 0x004e55af passes it
    // with the ship to 0x00424705.
    virtual tEntity* vfunction34();
    // HYPOTHESIS: the slot at offset 0x88 is a test tPhaserXBank's 0x004e5958 makes.
    virtual bool vfunction35();
    virtual bool vfunction36();
    virtual int vfunction37();
    virtual int vfunction38();
    virtual void vfunction39(float param_1);
    virtual void vfunction40(int param_1);
    virtual int vfunction41();
    virtual void vfunction42(int param_1);
    virtual int vfunction43();
    virtual int vfunction44(int param_1);
    virtual int vfunction45(int param_1);
    virtual char vfunction46();
    virtual void vfunction47(int param_1);
    virtual void vfunction48(int param_1);
    virtual void vfunction49(int param_1);
    virtual void vfunction50(int param_1);
    virtual void vfunction51();
    virtual void vfunction52();
    virtual void vfunction53(int param_1);
    virtual void vfunction54(int param_1);
    virtual void vfunction55(int param_1);
    virtual int vfunction56();
    virtual void vfunction57(int param_1);
    virtual int vfunction58();
    virtual void vfunction59(int param_1);
    virtual int vfunction60();
    virtual void vfunction61(int param_1);
    virtual void vfunction62();
    virtual void vfunction63();
    // HYPOTHESIS: the slot at offset 0xfc is a test 0x004e28fc makes before firing.
    virtual bool vfunction64();
    // HYPOTHESIS: the slot at offset 0x100 sets a mode byte; tPhaserXBank's 0x004e562b reads
    // its argument as a char, and 0x004d813c passes it the byte at +0xfc.
    virtual void vfunction65(char param_1);
    virtual char vfunction66();
    virtual void vfunction67(float param_1);
    // HYPOTHESIS: the slot at offset 0x10c returns a float that 0x0044c9bb weighs by slot 106.
    virtual float vfunction68();
    virtual void vfunction69(float param_1);
    // HYPOTHESIS: the slot at offset 0x114 returns a float that 0x004e23b5 caps its request at.
    virtual float vfunction70();
    // HYPOTHESIS: probably a virtual slot; its vtable index is not established.
    void fn_004d82cd(float *param_1);
    // HYPOTHESIS: member of tBaseWeapon by neighbourhood; it uses no member.
    void fn_004d82e3(float *param_1);
    // HYPOTHESIS: swaps two floats; 0x004d871f.
    void fn_004d871f(float *param_1, float *param_2);
    void fn_004d8732(int *param_1, int *param_2);
    // Slot 71 (offset 0x118) is tIndividualShipSystem's 0x00436759 in every weapon's vftable: it
    // stores its float argument at +0x40 (field_40).
    virtual void vfunction71(float param_1);
    virtual void vfunction72();
    virtual float vfunction73(float param_1, float param_2);
    virtual float vfunction74(float param_1, float param_2);
    virtual float vfunction75(float param_1);
    virtual float vfunction76(float param_1, float param_2);
    virtual void vfunction77(float param_1);
    virtual void vfunction78();
    virtual float vfunction79();
    virtual void vfunction80();
    virtual void vfunction81();
    virtual int vfunction82();
    virtual char vfunction83();
    virtual void vfunction84(char param_1);
    virtual int vfunction85();
    virtual int vfunction86(int param_1);
    virtual float vfunction87();
    virtual void vfunction88();
    virtual void vfunction89();
    virtual void vfunction90(float param_1, int param_2);
    virtual void vfunction91(int param_1, int param_2);
    virtual void vfunction92(int param_1);
    virtual int vfunction93();
    virtual void vfunction94(int param_1, int param_2);
    virtual void vfunction95();
    virtual bool vfunction96();
    virtual bool vfunction97();
    virtual void vfunction98();
    virtual void vfunction99(int param_1, int param_2);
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
    // HYPOTHESIS: members read by vfunction102, placed by offset.
    char pad_04[8];
    // HYPOTHESIS: a type id that tPhaserBank's 0x004e2aaa switches on, with values 44 to 49.
    int field_0c;
    int field_10;
    char pad_14[0x18 - 0x14];
    // HYPOTHESIS: the id 0x00453c60 returns for a name; tESGLance's constructor 0x004ddddd stores
    // it here.
    int field_18;
    char pad_1c[0x24 - 0x1c];
    // HYPOTHESIS: a list of child weapons, walked by vfunction76.
    fn_004d8219_list *field_24;
    char pad_28[4];
    // HYPOTHESIS: a weapon object at offset 0x2c whose slot 143 (offset 0x238) 0x004d76f8 forwards to.
    fn_004e20f4_field2c_type *field_2c;
    char pad_30[4];
    float field_34;
    float field_38;
    float field_3c;
    float field_40;
    char pad_44[1];
    char field_45;
    char field_46;
    char pad_47[0x21];
    float field_68;
    char pad_6c[0x5c];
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
    char pad_f0[4];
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
