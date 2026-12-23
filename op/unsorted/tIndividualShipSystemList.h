//	tIndividualShipSystemList.h: tIndividualShipSystemList, a list of a ship's systems.
// Evidence:  class (original file unknown)

#ifndef tIndividualShipSystemList_h
#define tIndividualShipSystemList_h 1

#include "unsorted/tValueBase.h"

class tIndividualShipSystem;
class tSFCStream;

// Defined in unsorted/fn_00452DE1.cpp.
long fn_00452f97(tSFCStream& buf, long param_2, unsigned char flags);

class tIndividualShipSystemList
{
public:
    // HYPOTHESIS: the constructor starts at 0x00437153; its body is recorded at 0x0043715d.
    tIndividualShipSystemList();
    // HYPOTHESIS: slots 1..21 are not recovered; slot 22 adds a member (tShieldGroup slot 108);
    // slot 2 returns the first member and slot 5 the one after its argument (null at the end).
    // Slot 0 is the scalar deleting destructor (0x00437424).
    virtual ~tIndividualShipSystemList();
    virtual void vfunction1();
    virtual class tIndividualShipSystem* vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual class tIndividualShipSystem* vfunction5(class tIndividualShipSystem* pSystem);
    virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8(); virtual void vfunction9(); virtual void vfunction10();
    virtual void vfunction11(); virtual void vfunction12();
    // Slot 13: the vftable (0x00799ed8) holds the list base's mRemoveFromList (0x00626a10) here;
    // slot 23 (0x004373f7) calls it with its argument and tests the byte it returns for 1.
    virtual unsigned char vfunction13(class tIndividualShipSystem* pSystem);
    virtual void vfunction14(); virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18();
    // Slot 19: the list base's mDeleteListMembers (0x00626b50); slot 24 (0x0043741c) calls it.
    virtual void vfunction19();
    virtual void vfunction20(); virtual void vfunction21(); virtual void vfunction22(class tIndividualShipSystem* pSystem);
    // Slot 23 (0x004373f7): removes its argument through slot 13; when that returns 1, deletes
    // the system (its slot 0 with 1) and returns true, else false.
    virtual bool vfunction23(class tIndividualShipSystem* pSystem);
    // HYPOTHESIS: slot 24 (+0x60) is called with no argument by ~tShipSystemsFighter
    // (0x00444558) before its members are destroyed; a clean-up step. Its body (0x0043741c)
    // calls slot 19 and returns true.
    virtual bool vfunction24();
    // HYPOTHESIS: slots 25 to 27 take the stream, flag word and context of tIndividualShipSystem's
    // slots 22 and 23. Slot 25 (0x004532a9) returns its flag word; with flag 2 it hands every
    // member to the member's slot 21, else it reads ids and hands the system slot 32 finds to
    // its slot 20. Slot 26 (0x00453385) does the latter (flags 1, or 5 with flag 4). Slot 27
    // (0x00453326) hands members from param_3 on (from slot 2 when null) to their slot 19 and
    // returns the member after the last one handled.
    virtual unsigned int vfunction25(int param_1, unsigned int param_2, unsigned int param_3);
    virtual void vfunction26(int param_1, unsigned int param_2);
    virtual tIndividualShipSystem* vfunction27(int param_1, int param_2, tIndividualShipSystem* param_3);
    virtual void vfunction28(int param_1);	// +0x70; 0x004453f0 passes one int
    // HYPOTHESIS: slots 29 and 30 (+0x74, +0x78): 0x00444926 passes a float, a float's
    // address and a float (slot 30 also a zero int) and uses the float each returns.
    virtual float vfunction29( float param_1, float* param_2, float param_3 );
    virtual float vfunction30( float param_1, float* param_2, float param_3, int param_4 );
    // HYPOTHESIS: slot 31 (0x00454291) reads one of three float members, picked by its argument.
    // It carries the analysis name (counted from one), as do the two slots after it.
    virtual float vfunction32(int param_1);
    // Slot 32 (0x00453bd8): the first non-null result of its members' slot 44 for the argument.
    virtual class tIndividualShipSystem* vfunction33(int param_1);
    // HYPOTHESIS: slot 33 (0x00453c0a) calls slot 77 of every member system. It carries the
    // analysis name, which counts from one, unlike the slot-numbered names above.
    virtual void vfunction34();
    // HYPOTHESIS: slot 34 (0x00453c30) passes its float to slot 76 of every member system.
    virtual void vfunction35(float param_1);
    // HYPOTHESIS: int; 0x00448ef5 tail-calls it, and 0x0044ab19 stores that slot's result in m740.
    int fn_00453cb7();
    // HYPOTHESIS: a float 0x0044a4c4 adds to its values, read through an inline call (fld then
    // faddp, not an fadd from memory).
    float get_428() const { return field_428; }
    // Adds its float to the first value below and to one picked by the system's kind.
    void fn_00453dc4(tIndividualShipSystem* pSystem, float param_2);
    char pad04[0x428 - 4];	// HYPOTHESIS: layout unknown
    float field_428;
    char pad42c[0x434 - 0x42c];
    // HYPOTHESIS: tMinMaxFloat values: 0x00453dc4 calls their slot 2 and reads the float at +0x18.
    tMinMaxFloat m434;
    char pad458[0x480 - 0x458];
    tMinMaxFloat m480;
    char pad4a4[0x4c8 - 0x4a4];
    tMinMaxFloat m4c8;
    char pad4ec[0x510 - 0x4ec];
    tMinMaxFloat m510;
    char pad534[0x55c - 0x534];
    tMinMaxFloat m55c;	// ends at 0x580: tShieldGroup allocates 0x580 bytes
};

#endif
