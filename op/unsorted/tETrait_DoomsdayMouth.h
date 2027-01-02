//	tETrait_DoomsdayMouth.h: tETrait_DoomsdayMouth.
#ifndef tETrait_DoomsdayMouth_h
#define tETrait_DoomsdayMouth_h 1

#include "unsorted/tETrait.h"

// HYPOTHESIS: what the mouth holds at +0x24; only the slot its destructor calls (+0x24) is known.
class fn_0053648b_Object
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
};

class tETrait_DoomsdayMouth : public tETrait
{
public:
    // 0x00536419.
    tETrait_DoomsdayMouth();
    virtual ~tETrait_DoomsdayMouth();

    virtual void vfunction3(void *a);
    virtual int vfunction5(int aMode, tPoint3 *aPoint, float *aValue);
    virtual const char* vfunction6();

    float field_10;
    // HYPOTHESIS: the constructor does not set it.
    int field_14;
    // The mouth's place, relative to the entity.
    tPoint3 field_18;
    // HYPOTHESIS: the creator (0x00536938) allocates 0x28 bytes; the last dword is not known.
    // HYPOTHESIS: a pointer; the constructor clears it and the destructor calls through it.
    fn_0053648b_Object* field_24;
};

#endif
