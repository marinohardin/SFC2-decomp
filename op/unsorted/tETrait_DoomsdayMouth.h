//	tETrait_DoomsdayMouth.h: tETrait_DoomsdayMouth.
#ifndef tETrait_DoomsdayMouth_h
#define tETrait_DoomsdayMouth_h 1

#include "unsorted/tETrait.h"

class tETrait_DoomsdayMouth : public tETrait
{
public:
    // 0x00536419.
    tETrait_DoomsdayMouth();

    virtual void vfunction3(void *a);
    virtual int vfunction5(int aMode, tPoint3 *aPoint, float *aValue);
    virtual const char* vfunction6();

    float field_10;
    // HYPOTHESIS: the constructor does not set it.
    int field_14;
    // The mouth's place, relative to the entity.
    tPoint3 field_18;
    // HYPOTHESIS: the creator (0x00536938) allocates 0x28 bytes; the last dword is not known.
    int field_24;
};

#endif
