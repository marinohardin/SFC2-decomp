//	tETrait_Explosion.h: tETrait_Explosion, the trait FUN_0040fe6c looks up by the name
//	"tETrait_Explosion".
// Evidence:  class (RTTI: base tETrait, vftable 0x007b05dc; original file unknown)

#ifndef tETrait_Explosion_h
#define tETrait_Explosion_h 1

#include "unsorted/tETrait.h"

void *fn_004f2cb9();	// HYPOTHESIS: the return type (the object the constructor keeps at +0x2c)

// The vftable 0x007b05dc overrides slots 3, 4 and 5 (0x00536fcf, 0x00537052, 0x00536f73). Slot 4
// with mode 1 stores the float its third argument points to at +0x1c and the point of its second
// at +0x20; slot 3 reads the double at +0x10 against the clock global at 0x00c7c148, keeps the
// fraction in +0x18 and, below 1, calls slot 11 (offset 0x2c) of the object at +0x2c. The size is
// RTTI's estimate (48 bytes), which the last member fills.
class tETrait_Explosion : public tETrait
{
public:
    tETrait_Explosion();
    virtual ~tETrait_Explosion();
    virtual void vfunction4();
    virtual int vfunction5(int aMode, tPoint3 *aPoint, float *aValue);
    virtual const char *vfunction6();

    double  field_10;   // the start time
    float   field_18;
    float   field_1c;
    tPoint3 field_20;
    void    *field_2c;  // HYPOTHESIS: the type (an object with a vftable)
};

typedef char tETrait_Explosion_size_is_0x30[sizeof(tETrait_Explosion) == 0x30 ? 1 : -1];

#endif	// tETrait_Explosion_h
