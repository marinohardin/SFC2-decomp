//	tSphere.h: tSphere, a sphere mesh.
// Evidence:  class (RTTI .?AVtSphere@@, vtable 0x00798488; original file unknown)

#ifndef tSphere_h
#define tSphere_h 1

#include "Tiger/tvectormath.h"

class fn_0040f87f_Target;
struct fn_0040f15a_Face;

// tSphere::vfunction10 (0x0040f99d) takes a tMatrix by value (it returns with ret 0x44) and
// transforms each 12-byte vertex of field_4 with tMatrix::mTransform (0x0069c970).
class tSphere {
public:
    // Inlined into tPrimitiveSphere's constructor (0x004ec275).
    tSphere() { vfunction11(); }
    // Vtable 0x00798488 slot 0; the body at 0x004ec26a sets the vtable and calls vfunction3.
    virtual ~tSphere();
    // HYPOTHESIS: vtable 0x00798488 slot 1 (slot 0 is the deleting destructor). It returns in
    // al (mov al,1 / xor al,al) and its shared epilogue 0x0040f86c pops seven stack words
    // (ret 0x1c). The call in t3DVisual_Sun's constructor (0x0042f230, at 0x0042f29e) pushes
    // float, int, int, a 12-byte value built in place by the three-float constructor at
    // 0x0041c983, then a float: so the fourth argument is a tPoint3 by value.
    virtual bool vfunction2(float radius, int param_2, int param_3, tPoint3 param_4, float param_5);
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
    // tPrimitiveSphere (0x0040d58f) hands the same five members to the view: the second name of
    // each is the one that function uses, with the type the view takes.
    union
    {
        int *field_4;
        tPoint3 *field_0x04;    // vertices, count in field_0x08
    };
    union
    {
        int field_8;
        int field_0x08;
    };
    union
    {
        int field_c;
        int field_0x0c;
    };
    union
    {
        int **field_10;
        void **field_0x10;
        fn_0040f15a_Face **field_0x10_faces;    // as vfunction2 builds them
    };
    // HYPOTHESIS: bit 0 of field_14 records whether field_28 is set (vfunction5).
    union
    {
        int field_14;
        int field_0x14;    // passed by address to the view's vfunction80
    };
    // HYPOTHESIS: four bytes, which vfunction2 sets one at a time; vfunction8 sets them whole.
    union
    {
        int field_18;
        unsigned char field_0x18[4];
    };
    // HYPOTHESIS: field_1c is a float clamped to [0, 1] by vfunction9.
    float field_1c;
    float field_20;    // vfunction2 clears both with floating-point stores
    float field_24;
    int field_28;
};

// HYPOTHESIS: 0x2c, the end of the last member the functions read; no allocation confirms it.
typedef char tSphere_size_is_0x2c[sizeof(tSphere) == 0x2c ? 1 : -1];

// HYPOTHESIS: the one sphere every sun draws. t3DVisual_Sun's slot 6 (0x0042f358) passes it to
// tSphere::vfunction4 by address; its constructor (0x0042f230) builds it once, testing and then
// setting the byte at 0x008f5888. 0x0042f20b tears it down (sets tSphere's vtable, calls
// vfunction3) under a guard bit at 0x008f5889. Where the original defines it is not known.
extern tSphere g_008f5890;
extern char g_008f5888;

#endif	// tSphere_h
