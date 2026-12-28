//	tETrait_PlasmaVent.h: tETrait_PlasmaVent, the trait that vents plasma from an entity.
// Evidence:  class (RTTI: base tETrait, vftable 0x007b066c; original file unknown)

#ifndef tETrait_PlasmaVent_h
#define tETrait_PlasmaVent_h 1

#include "unsorted/tETrait.h"
#include "unsorted/fn_0053735b_Object.h"

// 0x1c90 bytes (tETrait_Creator_PlasmaVent's slot 1, 0x00537b87, allocates that much). The
// constructor 0x005373f2 builds tETrait inline, constructs 180 particles of 0x24 bytes from +0x2e0
// (0x0053735b each) and clears the 180 pointers from +0x10. The vftable overrides slots 0, 2, 3, 4
// and 5 (0x005374ad, 0x005376cc, 0x005374d0, 0x00537a9c, 0x005374a7).
// Slot 4 (0x00537a9c), mode 1: points at +0x1c4c and +0x1c34 from its second argument (six
// floats), half the third at +0x1c58, a random rate at
// +0x1c68 and the clock global at 0x00c7c150 at +0x1c70, +0x1c78 and +0x1c80; mode 0x1000: a
// function at +0x1c88 and its argument at +0x1c8c, which slot 3 calls instead of looking the
// entity up. Slot 3 (0x005374d0) keeps the particles still alive in the pointer array, their count
// at +0x1c30, and the time fraction at +0x1c60.
class tETrait_PlasmaVent : public tETrait
{
public:
    tETrait_PlasmaVent() throw();    // HYPOTHESIS: throw() (the creator's slot 1 has no EH frame)
    virtual ~tETrait_PlasmaVent();
    virtual void vfunction3(void *a);
    virtual void vfunction4();
    virtual int vfunction5(int aMode, tPoint3 *aPoint, float *aValue);
    virtual const char *vfunction6();

    void    *field_10[180];          // HYPOTHESIS: the type (pointers to the particles still alive)
    fn_0053735b_Object field_2e0[180];    // the particles (0x24 bytes, a flag at +0x18)
    int     field_1c30;
    tPoint3 field_1c34;
    char    field_1c40[0xc];         // HYPOTHESIS: 0x00537399 and 0x0069cae0 take its address
    tPoint3 field_1c4c;
    float   field_1c58;
    char    field_1c5c[4];
    double  field_1c60;
    double  field_1c68;
    double  field_1c70;
    double  field_1c78;
    double  field_1c80;
    void    *field_1c88;             // HYPOTHESIS: the type (a function slot 3 calls with +0x1c8c)
    void    *field_1c8c;
};

typedef char tETrait_PlasmaVent_size_is_0x1c90[sizeof(tETrait_PlasmaVent) == 0x1c90 ? 1 : -1];

#endif	// tETrait_PlasmaVent_h
