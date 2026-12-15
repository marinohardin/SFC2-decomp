//	tSphere.h: tSphere, a sphere mesh.
// Evidence:  class (RTTI .?AVtSphere@@, vtable 0x00798488; original file unknown)

#ifndef tSphere_h
#define tSphere_h 1

#include "Tiger/tvectormath.h"

class fn_0040f87f_Target;

// tSphere::vfunction10 (0x0040f99d) takes a tMatrix by value (it returns with ret 0x44) and
// transforms each 12-byte vertex of field_4 with tMatrix::mTransform (0x0069c970).
class tSphere {
public:
    // HYPOTHESIS: vtable 0x00798488 slot 1 (slot 0 is the deleting destructor). The body at
    // 0x0040f164 reads six arguments at [ebp+8]..[ebp+0x1c] as float, int, int, float, float,
    // float, returns in al (mov al,1 / xor al,al) and ends with ret 0x18 at 0x0040f87c.
    virtual bool vfunction2(float radius, int param_2, int param_3, float param_4, float param_5, float param_6);
    // HYPOTHESIS: vtable slot 2.
    virtual void vfunction3();
    // HYPOTHESIS: vtable slot 3.
    virtual void vfunction4(fn_0040f87f_Target *param_1);
    // HYPOTHESIS: a later vtable slot; its position is not yet placed.
    virtual void vfunction11();
    // HYPOTHESIS: vtable slot 4.
    virtual void vfunction5(int param_1);
    // HYPOTHESIS: a later vtable slot; its position is not yet placed.
    virtual void vfunction7(int param_1);
    // HYPOTHESIS: a later vtable slot; its position is not yet placed.
    virtual void vfunction8(int *param_1);
    // HYPOTHESIS: a later vtable slot; its position is not yet placed.
    virtual void vfunction9(float param_1);
    // HYPOTHESIS: a later vtable slot; its position is not yet placed.
    virtual void vfunction10(tMatrix param_1);
    // HYPOTHESIS: not a member of its own but the shared epilogue of a member that takes seven
    // stack arguments (0x0040f86c, see its definition); declared here so that it is a member.
    bool FUN_0040f86c(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);

    // HYPOTHESIS: field types are unknown beyond what vfunction3 shows: field_4 is a heap
    // buffer with field_8 its length, field_10 a heap array of field_c heap buffers.
    int *field_4;
    int field_8;
    int field_c;
    int **field_10;
    // HYPOTHESIS: bit 0 of field_14 records whether field_28 is set (vfunction5).
    int field_14;
    int field_18;
    // HYPOTHESIS: field_1c is a float clamped to [0, 1] by vfunction9.
    float field_1c;
    int field_20;
    int field_24;
    int field_28;
};

// HYPOTHESIS: 0x2c, the end of the last member the functions read; no allocation confirms it.
typedef char tSphere_size_is_0x2c[sizeof(tSphere) == 0x2c ? 1 : -1];

#endif	// tSphere_h
