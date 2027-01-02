//	tIndividualShipSystem.h: tIndividualShipSystem and tRepairableShipSystem, the ship system
//	bases shared by tCloakSystem, tShieldSystem and the other ship systems.
// Evidence:  class (original file unknown)

#ifndef tIndividualShipSystem_h
#define tIndividualShipSystem_h 1

// HYPOTHESIS: returns a handle stored at +0x18; called with the system's display name.
int __cdecl fn_00453c60(const char* name, int a2, int a3);

struct vfunction33_result
{
    // HYPOTHESIS: a truth test; tSensorGroupSystem's 0x0043f2e3 sets its ECM and ECCM when it
    // holds for the owner.
    char fn_0041021f();
    int fn_00410223();
    void fn_00410227(int value);
    int fn_00410231();
    void fn_00410239(int value);
    void fn_00410243(int team, int value);
    void fn_004102a0(int value);

    char pad00[0x1c];
    int field_1c;
    char pad20[0x5c - 0x20];
    // HYPOTHESIS: the flag fn_0041021f returns.
    char field_5c;
    // HYPOTHESIS: a flag; tShuttleBaySystem's 0x0044ea7e skips its recall step while it is set.
    bool field_5d;
    char pad5e[0x60 - 0x5e];
    // HYPOTHESIS: a fleet ID; 0x0043e0ed passes it to fn_004274f4.
    int field_60;
    // HYPOTHESIS: a value fn_00410223 returns.
    int field_64;
    // HYPOTHESIS: a pointer fn_00410239 stores (AI data).
    int field_68;
    char pad6c[0x110 - 0x6c];
    bool field_110;
    char pad111[0x86c - 0x111];
    // HYPOTHESIS: a kind or index read by tShieldSystem to pick a sound event.
    int field_86c;
    // HYPOTHESIS: a kind; tShieldGroup fixes its reinforcement capacitor at 100 when it is 0x13.
    int field_870;
    int field_874; // HYPOTHESIS: a kind, as tEntityShip's field_874; both compare it with 1.
    char pad878[0x944 - 0x878];
    // HYPOTHESIS: a 1-based index read by tShieldGroup to pick its minimum shield level.
    int field_944;
    char pad948[0xacc - 0x948];
    // HYPOTHESIS: an integer tSensorGroupSystem's 0x0043f2e3 adds to its environmental ECM.
    int field_acc;
};

// HYPOTHESIS: a global object pointer at 0x00967af4 whose vftable slot 3 answers a yes/no
// question (the cloak is not engaged while it says yes). Read by tCloakSystem and tShieldGroup.
class fn_00967af4_type
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual bool vfunction4(); // slot 3
};
extern fn_00967af4_type* g_00967af4;
class fn_owner_slot78_result;

// HYPOTHESIS: the object the owner's slot 79 returns; only two of its methods are known.
class fn_owner_slot79_result
{
public:
    char fn_0043c019();
    // HYPOTHESIS: returns a float; tTractorSystem's slot 38 (0x004550e7) compares it with 0.25.
    float fn_0043c4e2();
    // HYPOTHESIS: only the byte 0x0043c019 returns is known.
    // MATCH-ONLY: a switch, as this header is widely included; set by the unit that defines it.
#if defined( FN_OWNER_SLOT79_RESULT_FIELDS )
    char pad00[0xb1];
    char field_b1;
#endif
};

// HYPOTHESIS: the owning ship; vftable slot 43 answers a yes/no question and slot 107 returns
// an object with an id at +0x1c.
class fn_owner_type
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual void vfunction16();
    virtual void vfunction17();
    virtual void vfunction18();
    virtual void vfunction19();
    virtual void vfunction20();
    virtual void vfunction21();
    virtual void vfunction22();
    virtual void vfunction23();
    virtual void vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28();
    virtual void vfunction29();
    virtual void vfunction30();
    virtual void vfunction31();
    virtual void vfunction32();
    virtual void vfunction33();
    virtual void vfunction34();
    virtual void vfunction35();
    virtual void vfunction36();
    virtual void vfunction37();
    virtual void vfunction38();
    virtual void vfunction39();
    virtual void vfunction40();
    virtual void vfunction41();
    virtual void vfunction42();
    virtual bool vfunction43();
    virtual bool vfunction44(); // slot 43
    virtual void vfunction45();
    virtual void vfunction46();
    virtual void vfunction47();
    virtual void vfunction48();
    virtual void vfunction49();
    virtual void vfunction50();
    virtual void vfunction51();
    virtual void vfunction52();
    virtual void vfunction53();
    virtual void vfunction54();
    virtual void vfunction55();
    virtual void vfunction56();
    virtual void vfunction57();
    virtual void vfunction58();
    virtual void vfunction59();
    virtual void vfunction60();
    virtual void vfunction61();
    virtual void vfunction62();
    virtual void vfunction63();
    virtual void vfunction64();
    virtual void vfunction65();
    virtual void vfunction66();
    virtual void vfunction67();
    virtual void vfunction68();
    virtual void vfunction69();
    virtual void vfunction70();
    virtual class tDamageControlGroupSystem* vfunction71(); // slot 70, may be null
    virtual void vfunction72();
    virtual void vfunction73();
    virtual void vfunction74();
    virtual void vfunction75();
    virtual void vfunction76();
    virtual void vfunction77();
    virtual void vfunction78();
    virtual fn_owner_slot78_result* vfunction79(); // slot 78, may be null
    virtual fn_owner_slot79_result* vfunction80(); // slot 79, may be null
    virtual void vfunction81();
    virtual void vfunction82();
    virtual void vfunction83();
    virtual void vfunction84();
    virtual void vfunction85();
    virtual void vfunction86();
    virtual void vfunction87();
    virtual void vfunction88();
    virtual void vfunction89();
    virtual void vfunction90();
    virtual void vfunction91();
    virtual void vfunction92();
    virtual void vfunction93();
    virtual void vfunction94();
    virtual void vfunction95();
    virtual void vfunction96();
    virtual void vfunction97();
    virtual void vfunction98();
    virtual void vfunction99();
    virtual void vfunction100();
    virtual void vfunction101();
    virtual void vfunction102();
    virtual void vfunction103();
    virtual void vfunction104();
    virtual void vfunction105();
    virtual void vfunction106();
    // HYPOTHESIS: slot 106 takes one float; tShieldGroup::vfunction106 passes it 0.
    virtual void vfunction107(float param_1);
    virtual struct vfunction33_result* vfunction108(); // slot 107
};

// HYPOTHESIS: a global object at 0x0090be9c; vftable slot 6 returns an unsigned count and
// +0x20 holds an unsigned total.
#include "unsorted/fn_0090be9c_type.h"















// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

// HYPOTHESIS: a global object pointer at 0x0084b47c whose vftable slot 6 takes an event id
// and a value.
class fn_0084b47c_type
{
public:
    virtual void vfunction1();
    // Slot 1; tState_Startup (0x00484340) passes it what tApplication::fn_0069aa00 returns.
    virtual void vfunction2(int window);
    virtual void vfunction3();
    virtual void vfunction4();
    // HYPOTHESIS: slot 4; says whether the handle slot 6 returned is still in use (0x004550e7).
    virtual bool vfunction5(int handle);
    virtual char vfunction6(); // slot 5 (offset 0x14), a flag; 0x0046194c waits while it is set
    virtual int vfunction7(int event, int value); // slot 6; 0x004550e7 keeps the result
    // HYPOTHESIS: slot 7; 0x004550e7 passes it that handle, then clears it.
    virtual void vfunction8(int handle);
    virtual void vfunction9();
#ifdef TINDIVIDUALSHIPSYSTEM_SLOT9_TAKES_VOICE	// MATCH-ONLY: declared in every unit it changes 0x004dae0e
    // HYPOTHESIS: slot 9 (offset 0x24); 0x00510b55 passes it a voice message and -1, keeps the handle.
    virtual int vfunction10(int event, int value);
#else
    virtual void vfunction10();
#endif
    virtual void vfunction11();
    virtual void vfunction12();
    virtual int vfunction13(int value); // slot 12; 0x00454930 keeps the result as slot 13's handle
    // HYPOTHESIS: slot 13; tTractorSystem's destructor (0x004545eb) passes it its handle at +0x13c
    // and what 0x0045371c returns.
    virtual void vfunction14(int handle, int value);
    // Slot 14 (offset 0x38); 0x0041ddbd calls it with 3 and an ID and keeps the result at +0x254.
    // HYPOTHESIS: the argument names.
    virtual int vfunction15(int kind, int handle);
    // Slot 15 (offset 0x3c); 0x0041de27 passes it what slot 14 returned, the same kind and ID.
    // HYPOTHESIS: the argument names and the return type.
    virtual void vfunction16(int handle, int kind, int id);
    // Slots 16, 18, 23 and 27; tState_Startup (0x00484340) passes them the "Sound" settings
    // GlobalVolume, VoiceVolume, MusicVolume and MaxChannels.
    virtual void vfunction17(int volume);
    // Slot 17 (offset 0x44) returns an int; tSoundVolBar's constructor (0x004c1155) starts from it.
    virtual int vfunction18();
    virtual void vfunction19(int volume);
    virtual int vfunction20(); // slot 19 (offset 0x4c); tVoiceVolBar (0x004c136d)
    // HYPOTHESIS: slot 20 (offset 0x50); 0x0047b8f7 passes 0x1c, whose meaning is not known.
    virtual void vfunction21(int a);
    virtual void vfunction22(double param_1, char param_2); // slot 21 (offset 0x54)
    virtual void vfunction23();
    virtual void vfunction24(int volume);
    // Slot 24 (offset 0x60) returns an int; tMusicVolBar's constructor (0x004c1261) starts from it.
    virtual int vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28(int channels);
};
extern fn_0084b47c_type* g_0084b47c;

#include "unsorted/tListMember.h"



class tShieldSystem;

class tSFCStream;

class tIndividualShipSystem : public tListMember
{
public:
    // body at 0x004533e2
    tIndividualShipSystem();
    // HYPOTHESIS: the return type; tTractorSystem's destructor passes the result on as a value.
    int fn_0045371c();
    // 0x00453471: stores this class's vftable (0x0079e124), as the constructor does.
    virtual ~tIndividualShipSystem();
    // vftable slots 1..45, not yet identified
    virtual void vfunction2();
    virtual tListMember *vfunction3();
    virtual tListMember *vfunction4();
    virtual tListMember *vfunction5();
    virtual void vfunction6(tListMember *aMember);
    virtual void vfunction7(tListMember *aMember);
    virtual void vfunction8();
    virtual int vfunction9();
    // HYPOTHESIS: slot 9 returns an int; tShuttleBaySystem's 0x0044edc8 tests it for > 0.
    virtual int vfunction10();
    virtual int vfunction11();
    virtual void vfunction12(int param_1);
    virtual int vfunction13();
    // HYPOTHESIS: slot 13; says whether the type index at +0xc is in the range 0..0x35.
    virtual bool vfunction14();
    // HYPOTHESIS: slot 14; says whether the type index at +0xc is 0x36.
    virtual bool vfunction15();
    // HYPOTHESIS: slot 15; returns the dword at +0x20.
    virtual int vfunction16();
    // HYPOTHESIS: slot 16 returns an int; tShuttleBaySystem's override adds to it.
    virtual int vfunction17();
    // HYPOTHESIS: slot 17; stores its argument in the dword at +0x18.
    virtual void vfunction18(int param_1);
    // HYPOTHESIS: slot 18; stores its argument in the dword at +0x20 (read by slot 15) and keeps the global
    // at 0x0090b518 above every value stored.
    virtual void vfunction19(int param_1);
    // HYPOTHESIS: slots 19 to 21 take a stream and a flag word as slots 22 and 23 do; the list's
    // slots 27 (0x00453326) and 26 (0x00453385) call 19 and 20 with two arguments, and its
    // slot 25 (0x004532a9) calls 21 with three. Their results are not read.
    virtual void vfunction20(int param_1, unsigned int param_2);
    virtual void vfunction21(int param_1, unsigned int param_2);
    // Slot 21 (0x00452fdb) returns the flag word slot 22 gives it.
    virtual unsigned int vfunction22(int param_1, unsigned int param_2, unsigned int param_3);
    // HYPOTHESIS: slots 22 and 23 take a stream, a flag word and a context and return the
    // flag word; the flags select saving (0x08, or 0x80 without 0x20) or loading (0x40).
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    virtual unsigned int vfunction24(int param_1, unsigned int param_2, int param_3);
    // HYPOTHESIS: slot 24; says whether the type index at +0xc is in the range 0..0x1e.
    virtual bool vfunction25();
    // HYPOTHESIS: slot 25; says whether the type index at +0xc is in the range 0..0x2b.
    virtual bool vfunction26();
    // HYPOTHESIS: slot 26 returns a flag; 0x0044cced compares it with 1.
    virtual bool vfunction27();
    // HYPOTHESIS: slot 27 returns a flag; 0x0044ce2a compares it with 1.
    virtual bool vfunction28();
    // HYPOTHESIS: slot 28; says whether the type index at +0xc is in the range 0x1f..0x29.
    virtual bool vfunction29();
    // HYPOTHESIS: slot 29; says whether the type index at +0xc is in the range 0xd..0x14.
    virtual bool vfunction30();
    // HYPOTHESIS: slot 30; says whether the type index at +0xc is in 0..0x1e but not 0xb, 0x15 or 0x17.
    virtual bool vfunction31();
    // HYPOTHESIS: slot 31; says whether the type index at +0xc is in 0x1f..0x29 or is one of a few others.
    virtual bool vfunction32();
    // HYPOTHESIS: slot 32 returns the owning object (an int at +0x1c is read from it).
    virtual struct vfunction33_result* vfunction33();
    // HYPOTHESIS: slot 33; returns the entity the table at 0x008e1090 holds for the owner's ID.
    virtual class tEntity* vfunction34();
    // HYPOTHESIS: slot 34 returns a flag; tShuttleBaySystem's 0x0044efae tests it.
    virtual bool vfunction35();
    // HYPOTHESIS: slot 35; asks the entity manager's 0x004235fa test about the owner's ID.
    virtual unsigned char vfunction36();
    // Slot 36 (0x0045371c) takes nothing and returns the owner's value at +0x1c, or -1; the four
    // values 0x0043e09e pushes before it are arguments of the call after it.
    virtual int vfunction37();
    // HYPOTHESIS: slot 37; returns the ID of the entity slot 33 gives, or -1.
    virtual int vfunction38();
    // vftable slot 38 takes a float (the elapsed time): tRepairableShipSystem's override
    // (0x0043d696) reads it, and tCloakSystem, tSensorGroupSystem, tShuttleBaySystem and
    // tPhaserBank override it with a float.
    virtual void vfunction39(float param_1);
    // vftable slot 39 takes a float: tCloakSystem's override (0x004386bc) reads it.
    virtual void vfunction40(float param_1);
    // HYPOTHESIS: slot 40 returns another system, or null; tRepairableShipSystem's 0x0043d722
    // follows it from system to system.
    virtual tIndividualShipSystem* vfunction41();
    virtual void vfunction42();
    // HYPOTHESIS: slot 42; returns the owning ship at +0x2c.
    virtual fn_owner_type* vfunction43();
    // HYPOTHESIS: slot 43; returns a system looked up by its argument (0x00436884 uses the result).
    virtual tIndividualShipSystem* vfunction44(int param_1);
    // HYPOTHESIS: slot 44; forwards its argument to slot 43.
    virtual void vfunction45(int param_1);
    // HYPOTHESIS: slot 45; says whether the system is in a list (pointer at +0x24 set).
    virtual bool vfunction46();
    virtual void vfunction47(int value); // slot 46
    // HYPOTHESIS: vftable slot 47; takes an amount of damage off the system's level
    // (tShieldGroup slot 88 passes each shield at most its current level).
    virtual void vfunction48(int param_1);
    virtual void vfunction49(int value); // slot 48
    virtual void vfunction50(int param_1);
    virtual void vfunction51();
    // vftable slot 51; tIndividualShipSystem's own body is at 0x0043d66b.
    virtual void vfunction52();
    virtual void vfunction53(int param_1);
    // vftable slot 53; tIndividualShipSystem's own body is at 0x0043d68f.
    virtual void vfunction54(int param_1);
    // HYPOTHESIS: vftable slots 54 and 56 take a level; tShieldGroup passes each shield the
    // same integer to both.
    virtual void vfunction55(int param_1);
    // HYPOTHESIS: vftable slot 55; returns the system's current level as an int (tShieldGroup
    // reads each shield's through it).
    virtual int vfunction56();
    virtual void vfunction57(int param_1);
    // HYPOTHESIS: slot 57 returns an int; tShuttleBaySystem's 0x0044edc8 divides by it.
    virtual int vfunction58();
    virtual void vfunction59(int param_1);
    virtual void vfunction60();
    // HYPOTHESIS: slot 60; stores its argument in the dword at +0x1c.
    virtual void vfunction61(int param_1);
    virtual void vfunction62(); // slot 61
    virtual void vfunction63(); // slot 62
    // HYPOTHESIS: slot 63; returns the flag byte at +0x45.
    virtual bool vfunction64();
    virtual void vfunction65(char param_1);
    // HYPOTHESIS: slot 65; returns the byte at +0x30 set by slot 64.
    virtual char vfunction66();
    // HYPOTHESIS: slot 66; stores its argument in the dword at +0x38.
    virtual void vfunction67(float param_1);
    // HYPOTHESIS: slot 67; returns the float at +0x38 stored by slot 66.
    virtual float vfunction68();
    // HYPOTHESIS: slot 68; stores its argument in the dword at +0x34.
    virtual void vfunction69(float param_1);
    // HYPOTHESIS: slot 69 returns a float (tSensorGroupSystem's 0x0043f2cb returns a sum).
    virtual float vfunction70();
    // HYPOTHESIS: slot 70; stores its argument in the float at +0x40 (tCloakSystem writes it as a float).
    virtual void vfunction71(float param_1);
    // HYPOTHESIS: slot 71 returns a float, as tCloakSystem's override (0x0043894d) does.
    virtual float vfunction72();
    // HYPOTHESIS: slot 72 takes two floats and returns a float (tSensorGroupSystem's 0x0043f2e3).
    virtual float vfunction73(float param_1, float param_2);
    // HYPOTHESIS: slot 73 takes two floats; slot 74 passes its float and 0.0.
    virtual float vfunction74(float param_1, float param_2);
    virtual float vfunction75(float param_1);
    // HYPOTHESIS: slot 75; takes an amount and a second float it only forwards, and returns what is left of
    // the amount.
    virtual float vfunction76(float param_1, float param_2);
    // vftable slot 76; scales slot 57's value by the argument for slot 54, or forwards the
    // argument to every member system.
    virtual void vfunction77(float param_1);
    virtual void vfunction78();
    virtual float vfunction79();
    virtual void vfunction80();
    virtual void vfunction81();
    // Slot 81 returns an int: tRepairableShipSystem's vftable holds 0x00402fa5 (xor eax, eax)
    // there, and the bridge, battery, lab and damage control systems 0x00438c39 (returns 2).
    virtual int vfunction82();
    // HYPOTHESIS: slot 82; returns the byte at +0x44.
    virtual bool vfunction83();
    // HYPOTHESIS: slot 83; stores its argument in the byte at +0x44 read by slot 82.
    virtual void vfunction84(bool param_1);

    // +0x04 and +0x08 are tListMember's links.
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    // HYPOTHESIS: the group's list of member systems; tShieldGroup's constructor allocates it.
    class tIndividualShipSystemList* field_24;
    int field_28;
    // HYPOTHESIS: the owning ship (set from the constructor's first argument).
    class fn_owner_type* field_2c;
    // HYPOTHESIS: a byte set by slot 64 (vfunction65).
    char field_30;
    char pad31[0x34 - 0x31];
    float field_34;
    // HYPOTHESIS: a float; slot 67 returns it with fld, and tBaseWeapon's slot 66 takes a float.
    float field_38;
    // HYPOTHESIS: a float; slot 78 returns it with fld.
    float field_3c;
    float field_40;
    bool field_44;
    bool field_45;
    // HYPOTHESIS: a changed flag; slot 80 (vfunction81) sets it here and up the +0x28 chain.
    bool field_46;
    char pad47[0x48 - 0x47];
    double field_48;
    float field_50;
    // The double at +0x48 aligns the class to 8, so derived members start at +0x58:
    // tRepairableShipSystem's constructor stores its own fields from +0x58 on.
    char pad54[0x58 - 0x54];
};

class tRepairableShipSystem : public tIndividualShipSystem
{
public:
    tRepairableShipSystem();
    // Inline: tSensorGroupSystem's destructor (0x0043dff0) stores this class's vftable
    // (0x00799598) and then calls tIndividualShipSystem's.
    virtual ~tRepairableShipSystem();
    // vftable slot 9 override (body at 0x0043d709).
    virtual int vfunction9();
    // vftable slot 10 override (body at 0x0043d710): tail-calls slot 85.
    virtual int vfunction10();
    // vftable slot 22; saves or loads the repair fields (body at 0x0043d8b4).
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    // vftable slot 38 (body at 0x0043d696): counts field_68 down by the elapsed time and keeps
    // bit 0x10 of field_5c in step with it. Its overrides in tCloakSystem, tShuttleBaySystem,
    // tPhaserBank and tSpecialSensorSystem (0x0043dabd) call it directly.
    virtual void vfunction39(float param_1);
    // vftable slot 51 (body at 0x0043d657): calls slot 88, then the base's slot 51.
    virtual void vfunction51();
    // vftable slot 53 (body at 0x0043d670): calls slot 88, then the base's slot 53.
    virtual void vfunction53(int param_1);
    // HYPOTHESIS: slots 84, 85 and 87..90 are declared here, in slot order, so that slot 93
    // is vfunction94; their signatures are unknown.
    virtual int vfunction85();
    // vftable slot 85 (body at 0x0043d3b3): with 0, sums slot 85 over the member systems or
    // scales the missing level by field_78; otherwise asks the system slot 43 finds.
    virtual int vfunction86(int param_1);
    // vftable slot 86
    virtual float vfunction87();
    virtual void vfunction88();
    virtual void vfunction89();
    // vftable slot 89 (body at 0x0043d541); takes two arguments (ret 8) and returns a float.
    virtual float vfunction90(float param_1, int param_2);
    // vftable slot 90 (body at 0x0043d722); takes two arguments (ret 8).
    virtual void vfunction91(unsigned int param_1, int param_2);
    // HYPOTHESIS: vftable slot 91; stores its argument into field_78.
    virtual void vfunction92(int param_1);
    // HYPOTHESIS: vftable slot 92; returns field_78.
    virtual int vfunction93();
    // vftable slot 93 (the compiler calls it directly inside a constructor).
    virtual void vfunction94(int param_1, int param_2);
    // vftable slot 94
    virtual float vfunction95();
    // vftable slot 95; tests bit 0x10 of field_5c.
    virtual bool vfunction96();
    // vftable slot 96; tests field_5c for bits other than 0x10.
    virtual bool vfunction97();
    // vftable slot 97; returns slot 94's float.
    virtual float vfunction98();
    // vftable slot 98; stores its arguments into field_5c and field_58.
    virtual void vfunction99(int param_1, int param_2);

    // HYPOTHESIS: types follow the constructor's stores (fstp for floats, a register for the
    // rest); the meanings are not known.
    int field_58;
    int field_5c;
    float field_60;
    // HYPOTHESIS: a factor; the constructor sets it to 1.0.
    float field_64;
    float field_68;
    int field_6c;
    float field_70;
    int field_74;
    int field_78;
};

// FUNCTION: STARFLEETOP 0x00437142
inline int tIndividualShipSystem::vfunction9()
{
    return field_10 >> 7;
}

// FUNCTION: STARFLEETOP 0x00437149
inline int tIndividualShipSystem::vfunction10()
{
    return (field_10 + 0x7f) >> 7;
}

// Inline: tBaseWeapon's constructor (0x004d70eb) has it expanded.
// FUNCTION: STARFLEETOP 0x00436704
inline void tIndividualShipSystem::vfunction59(int param_1)
{
    vfunction57(param_1);
    vfunction55(param_1);
}

// Inline (declared in the class): the derived destructors store this class's vftable
// themselves. The original's one out-of-line copy (0x00439ce8, 11 bytes) follows
// tHullSystem's constructor (0x00439c49), whose unwind path calls it.
// FUNCTION: STARFLEETOP 0x00439ce8
inline tRepairableShipSystem::~tRepairableShipSystem()
{
}

#endif
