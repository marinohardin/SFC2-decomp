//	fn_0053735b_Object.h: the particle tETrait_PlasmaVent keeps 180 of.
// Evidence:  shared by unsorted/fn_0053735B.cpp (its members) and tETrait_PlasmaVent's slot 2

#ifndef fn_0053735b_Object_h
#define fn_0053735b_Object_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a constructor (it returns this) of a class the symbol table does not name; the
// member types follow from the stores, and the bytes between them are not touched here.
class fn_0053735b_Object
{
public:
    fn_0053735b_Object();
    void fn_00537379(const float *values);
    void fn_00537399(double elapsed, const tPoint3 &velocity);

    tPoint3 m00;
    tPoint3 m0c;    // m00 in camera space (0x005376cc transforms it there)
    unsigned char m18;
    float m1c;
    unsigned long m20;
};

#endif	// fn_0053735b_Object_h
