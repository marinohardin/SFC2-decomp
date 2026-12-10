//	tIndividualShipSystemList.h: tIndividualShipSystemList, a list of a ship's systems.
// Evidence:  class (original file unknown)

#ifndef tIndividualShipSystemList_h
#define tIndividualShipSystemList_h 1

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
    virtual void vfunction11(); virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14(); virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18(); virtual void vfunction19(); virtual void vfunction20(); virtual void vfunction21(); virtual void vfunction22(class tIndividualShipSystem* pSystem);
    virtual void vfunction23();
    // HYPOTHESIS: slot 24 (+0x60) is called with no argument by ~tShipSystemsFighter
    // (0x00444558) before its members are destroyed; a clean-up step.
    virtual void vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28();
    virtual void vfunction29();
    virtual void vfunction30();
    // HYPOTHESIS: slot 31 (0x00454291) reads one of three float members, picked by its argument.
    // It carries the analysis name (counted from one), as do the two slots after it.
    virtual float vfunction32(int param_1);
    virtual void vfunction33();
    // HYPOTHESIS: slot 33 (0x00453c0a) calls slot 77 of every member system. It carries the
    // analysis name, which counts from one, unlike the slot-numbered names above.
    virtual void vfunction34();
    // HYPOTHESIS: slot 34 (0x00453c30) passes its float to slot 76 of every member system.
    virtual void vfunction35(float param_1);
    char pad04[0x498 - 4];	// HYPOTHESIS: layout unknown
    float field_498;
    char pad49c[0x4e0 - 0x49c];
    float field_4e0;
    char pad4e4[0x528 - 0x4e4];
    float field_528;
    char pad52c[0x580 - 0x52c];	// HYPOTHESIS: tShieldGroup allocates 0x580 bytes
};

#endif
