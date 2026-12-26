//	tETrait_ElectricSpark.h: tETrait_ElectricSpark, the trait FUN_0040fe6c looks up by the name
//	"tETrait_ElectricSpark".
// Evidence:  class (RTTI: base tETrait, vftable 0x007b0594; original file unknown)

#ifndef tETrait_ElectricSpark_h
#define tETrait_ElectricSpark_h 1

#include "unsorted/tETrait.h"

typedef tMatrix *(*fn_00536b45_Callback)(void *);    // hands slot 2 (0x00536b45) the matrix to draw with

// The vftable 0x007b0594 overrides slots 0, 2, 3, 4 and 5 (0x005369f6, 0x00536b45, 0x00536a3f,
// 0x00536d3d, 0x005369f0). Slot 3 rebuilds the points at +0x18 on every update: point i is
// +0x28 plus i times +0x40, moved by a random offset of +0x10 times entry i of the table at
// +0x14. Slot 2 draws the points and calls the function at +0x50 with +0x54, which fills RTTI's
// estimate of the size (0x58). HYPOTHESIS: the members are typed from slots 2, 3 and 4 alone.
class tETrait_ElectricSpark : public tETrait
{
public:
    tETrait_ElectricSpark() throw();    // HYPOTHESIS: throw() (the creator's slot 1 has no EH frame)
    virtual ~tETrait_ElectricSpark();
    // MATCH-ONLY: the compiler's deleting destructor, written out as a member.
    tETrait_ElectricSpark* scalar_deleting_destructor( unsigned char flags );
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
    tPoint3 field_34;   // the last point
    tPoint3 field_40;   // the step from one point to the next
    float   field_4c;   // how long the spark lasts
    fn_00536b45_Callback field_50;  // without it, slot 2 asks the entity for the matrix
    void    *field_54;  // HYPOTHESIS: the type; the argument of field_50
};

typedef char tETrait_ElectricSpark_size_is_0x58[sizeof(tETrait_ElectricSpark) == 0x58 ? 1 : -1];

#endif	// tETrait_ElectricSpark_h
