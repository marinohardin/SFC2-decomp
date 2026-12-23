//	tETrait_ElectricSpark.h: tETrait_ElectricSpark, the trait FUN_0040fe6c looks up by the name
//	"tETrait_ElectricSpark".
// Evidence:  class (RTTI: base tETrait, vftable 0x007b0594; original file unknown)

#ifndef tETrait_ElectricSpark_h
#define tETrait_ElectricSpark_h 1

#include "unsorted/tETrait.h"

// The vftable 0x007b0594 overrides slots 0, 2, 3, 4 and 5 (0x005369f6, 0x00536b45, 0x00536a3f,
// 0x00536d3d, 0x005369f0). Slot 3 rebuilds the points at +0x18 on every update: point i is
// +0x28 plus i times +0x40, moved by a random offset of +0x10 times entry i of the table at
// +0x14. HYPOTHESIS: the members are typed from slot 3 alone, and RTTI's estimate of the size
// (0x58) leaves room for more after the last one.
class tETrait_ElectricSpark : public tETrait
{
public:
    virtual ~tETrait_ElectricSpark();
    virtual void vfunction3(void *a);
    virtual void vfunction4();
    virtual int vfunction5(int aMode, tPoint3 *aPoint, float *aValue);
    virtual const char *vfunction6();

    float   field_10;   // the width of the random offset
    float   *field_14;  // a scale for each point
    tPoint3 *field_18;  // the points
    int     field_1c;   // the number of points
    double  field_20;   // the start time
    tPoint3 field_28;   // the first point
    char    field_34[0xc];
    tPoint3 field_40;   // the step from one point to the next
    float   field_4c;   // how long the spark lasts
};

#endif	// tETrait_ElectricSpark_h
