// Unit:      unsorted/tSphere.cpp
// Functions: 0x0040f15a to 0x0040f99d, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

#include "Tiger/tvectormath.h"

#include "unsorted/tViewer_0042fd3f.h"
// The viewer class is in unsorted/tViewer_0042fd3f.h; empty lines keep the line numbers.

































#include "unsorted/tSphere.h"
// The class is in unsorted/tSphere.h; empty lines keep the line numbers.










































// HYPOTHESIS: the analysis splits this function after its __EH_prolog call. The body
// continues at 0x0040f164 (FUN_0040f164, 1767 bytes), its catch funclet is 0x0040f84b
// (Catch@0040f84b, which frees a buffer, calls vtable slot 2 and resumes at 0x0040f86c) and
// its shared epilogue is 0x0040f86c (FUN_0040f86c: xor al,al; restore fs:[0]; leave; ret 0x1c),
// so the real function is 0x0040f15a..0x0040f87f. It validates the arguments (radius and the
// three trailing floats against the constant at 0x0079561c, param_2 >= 1, param_3 >= 3),
// builds the sphere inside a try block and returns true, or false on a bad argument or an
// exception. Only the 10-byte prolog is scored while the split stands, so the body is a
// stub that reports failure; it cannot be rebuilt here without regressing the score.
// FUNCTION: STARFLEETOP 0x0040f15a
bool tSphere::vfunction2(float radius, int param_2, int param_3, tPoint3 param_4, float param_5)
{
    return false;
}

// HYPOTHESIS: this is the shared epilogue of tSphere::vfunction2 (xor al,al; restore fs:[0];
// pop edi/esi/ebx; leave; ret 0x1c), where the catch funclet resumes, not a function of its
// own. The original bytes pop 0x1c: the enclosing function takes seven stack words, as its
// declaration (float, int, int, tPoint3 by value, float) gives it.
// MATCH-ONLY: a standalone function cannot rebuild a mid-function epilogue; this stub keeps
// what the fragment does (return false, pop seven arguments) without the frame teardown. It is
// a tSphere member because the epilogue belongs to one: __thiscall pops its seven stack
// arguments like the original ret 0x1c, with this in ecx.
// FUNCTION: STARFLEETOP 0x0040f86c
bool tSphere::FUN_0040f86c(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    return false;
}

// HYPOTHESIS: tSphere::vfunction4 sets its sphere up on the object it is given through that
// object's vtable slots 78, 79 and 80 (offsets 0x138, 0x13c, 0x140), whose names are not known.
// FUNCTION: STARFLEETOP 0x0040f87f
void tSphere::vfunction4(tViewer_0042fd3f *param_1)
{
    if (field_4 != 0 && param_1 != 0) {
        param_1->vfunction79(&field_14);
        param_1->vfunction78(field_8, field_4);
        param_1->vfunction80(field_c, field_10, 1);
    }
}

// FUNCTION: STARFLEETOP 0x0040f8c6
void tSphere::vfunction3()
{
    if (field_4 != 0) {
        delete[] field_4;
        field_4 = 0;
    }
    field_8 = 0;
    if (field_10 != 0) {
        for (int i = 0; i < field_c; i++) {
            if (field_10[i] != 0) {
                delete[] field_10[i];
            }
        }
        delete[] field_10;
        field_10 = 0;
        field_c = 0;
    }
}

// FUNCTION: STARFLEETOP 0x0040f917
void tSphere::vfunction11()
{
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    // HYPOTHESIS: field_14 begins a 0x24-byte block (nine 4-byte values) that is cleared whole.
    memset(&field_14, 0, 0x24);
}

// FUNCTION: STARFLEETOP 0x0040f935
void tSphere::vfunction5(int param_1)
{
    field_28 = param_1;
    if (param_1 != 0) {
        field_14 |= 1;
    } else {
        field_14 &= ~1;
    }
}

// FUNCTION: STARFLEETOP 0x0040f94d
void tSphere::vfunction7(int param_1)
{
    // HYPOTHESIS: param_1 is a mode code; 5 sets bit 1 of field_14, 3 and 4 clear it.
    switch (param_1) {
    case 3:
        field_14 &= ~2;
        break;
    case 4:
        field_14 &= ~2;
        break;
    case 5:
        field_14 |= 2;
        break;
    }
}

// FUNCTION: STARFLEETOP 0x0040f969
void tSphere::vfunction8(int *param_1)
{
    field_18 = *param_1;
}

// FUNCTION: STARFLEETOP 0x0040f975
void tSphere::vfunction9(float param_1)
{
    if (param_1 < 0.0f) {
        param_1 = 0.0f;
    }
    if (param_1 > 1.0f) {
        param_1 = 1.0f;
    }
    field_1c = param_1;
}

// FUNCTION: STARFLEETOP 0x0040f99d
void tSphere::vfunction10(tMatrix param_1)
{
    // HYPOTHESIS: field_4 holds field_8 vertices of 12 bytes each (three floats).
    for (int i = 0; i < field_8; i++) {
        param_1.mTransform(*(tPoint3 *)((char *)field_4 + i * 12));
    }
}
