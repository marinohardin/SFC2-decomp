// Unit:      unsorted/tSphere.cpp
// Functions: 0x0040f15a to 0x0040f99d, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_spark_members	// for tPoint3::operator/=
#include <math.h>
#include <string.h>
extern "C" double fn_00737fa4(double);	// HYPOTHESIS: the C library's cos

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the class of the object tSphere::vfunction4 (0x0040f87f) is handed is not known.
// Only the three slots it calls are given their types; the earlier slots hold their places.
class fn_0040f87f_Target {
public:
    virtual void vfunction1();  virtual void vfunction2();  virtual void vfunction3();
    virtual void vfunction4();  virtual void vfunction5();  virtual void vfunction6();
    virtual void vfunction7();  virtual void vfunction8();  virtual void vfunction9();
    virtual void vfunction10(); virtual void vfunction11(); virtual void vfunction12();
    virtual void vfunction13(); virtual void vfunction14(); virtual void vfunction15();
    virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18();
    virtual void vfunction19(); virtual void vfunction20(); virtual void vfunction21();
    virtual void vfunction22(); virtual void vfunction23(); virtual void vfunction24();
    virtual void vfunction25(); virtual void vfunction26(); virtual void vfunction27();
    virtual void vfunction28(); virtual void vfunction29(); virtual void vfunction30();
    virtual void vfunction31(); virtual void vfunction32(); virtual void vfunction33();
    virtual void vfunction34(); virtual void vfunction35(); virtual void vfunction36();
    virtual void vfunction37(); virtual void vfunction38(); virtual void vfunction39();
    virtual void vfunction40(); virtual void vfunction41(); virtual void vfunction42();
    virtual void vfunction43(); virtual void vfunction44(); virtual void vfunction45();
    virtual void vfunction46(); virtual void vfunction47(); virtual void vfunction48();
    virtual void vfunction49(); virtual void vfunction50(); virtual void vfunction51();
    virtual void vfunction52(); virtual void vfunction53(); virtual void vfunction54();
    virtual void vfunction55(); virtual void vfunction56(); virtual void vfunction57();
    virtual void vfunction58(); virtual void vfunction59(); virtual void vfunction60();
    virtual void vfunction61(); virtual void vfunction62(); virtual void vfunction63();
    virtual void vfunction64(); virtual void vfunction65(); virtual void vfunction66();
    virtual void vfunction67(); virtual void vfunction68(); virtual void vfunction69();
    virtual void vfunction70(); virtual void vfunction71(); virtual void vfunction72();
    virtual void vfunction73(); virtual void vfunction74(); virtual void vfunction75();
    virtual void vfunction76(); virtual void vfunction77(); virtual void vfunction78();
    virtual void vfunction79(int param_1, int *param_2);      // +0x138
    virtual void vfunction80(int *param_1);                   // +0x13c
    virtual void vfunction81(int param_1, int **param_2, int param_3); // +0x140
};

#include "unsorted/tSphere.h"
// The class is in unsorted/tSphere.h; empty lines keep the line numbers.










































// HYPOTHESIS: one corner of a face; the first member indexes the vertices, the point is the
// averaged normal, the two floats the texture coordinates. Nothing here reads field_0x18.
struct fn_0040f15a_Corner
{
    unsigned short field_0x00;
    unsigned short pad02;
    tPoint3 field_0x04;
    float field_0x10;
    float field_0x14;
    int field_0x18;
};

// HYPOTHESIS: one face as the view takes it: corner count, normal and a pointer to the corners.
struct fn_0040f15a_Face
{
    int field_0x00;
    int field_0x04;
    tPoint3 field_0x08;
    int field_0x14;
    fn_0040f15a_Corner *field_0x18;
    fn_0040f15a_Corner field_0x1c[3];
};

// The catch block (0x0040f84b) and the shared epilogue (0x0040f86c) follow the body.
// HYPOTHESIS: not exact, and the score understates it: the rebuild is eight bytes short from the
// second face loop on, so the rest compares shifted. Four places differ: at 0x0040f3a1 the
// original stores ring before the two pops that follow the cosine call; at 0x0040f40c it adds the
// address of normals and the offset in the other order; from 0x0040f5b5 to 0x0040f64a it keeps
// param_3 in edi and spills corners, where the rebuild puts index in edi; and at 0x0040f736 the
// loops that sum the normals have their two counters in each other's stack slots. Tried without
// effect: the cosine through a float inline, the order of the loop's initializers, corners shared
// by both face loops, others' index stored before or after its floats, index += 2 in three places.
// FUNCTION: STARFLEETOP 0x0040f15a
bool tSphere::vfunction2(float radius, int param_2, int param_3, tPoint3 param_4, float param_5)
{
    if (radius > 0.0f && param_2 >= 1 && param_3 >= 3 && param_4.x > 0.0f && param_4.y > 0.0f && param_4.z > 0.0f) {
        vfunction3();
        field_14 = 2;
        field_0x18[2] = 0xff;
        field_0x18[1] = 0xff;
        field_0x18[0] = 0xff;
        field_0x18[3] = 0xff;
        field_1c = 0.0f;
        field_20 = 0.0f;
        field_24 = 0.0f;
        field_28 = 0;
        int faces = (param_2 + 1) * param_3 * 2;
        int vertices = (param_2 + 1) * param_3 + 2;
        int rows = param_2 + 2;
        field_8 = vertices;
        field_0x04 = new tPoint3[vertices];
        tPoint3 *normals = new tPoint3[vertices];
        field_c = faces;
        field_0x10_faces = new fn_0040f15a_Face *[faces];
        try {
            if (field_0x04 != 0 && normals != 0 && field_0x10_faces != 0) {
                for (int i = 0; i < field_c; i++) {
                    fn_0040f15a_Face *face = (fn_0040f15a_Face *)new char[sizeof(fn_0040f15a_Face)];
                    if (face == 0) {
                        throw 0;
                    }
                    memset(face, 0, sizeof(fn_0040f15a_Face));
                    field_0x10_faces[i] = face;
                    face->field_0x00 = 3;
                    face->field_0x04 = 0;
                    face->field_0x08.mSet(0.0f, 0.0f, 0.0f);
                    face->field_0x14 = 0;
                    face->field_0x18 = face->field_0x1c;
                }
            } else {
                throw 0;
            }
        } catch (...) {
            if (normals != 0) {
                delete[] normals;
            }
            vfunction3();
            return false;
        }

        field_0x04[0].mSet(0.0f, radius * param_4.y, 0.0f);
        normals[0].mSet(0.0f, 1.0f, 0.0f);
        int last = vertices - 1;
        field_0x04[last].mSet(0.0f, -(radius * param_4.y), 0.0f);
        normals[last].mSet(0.0f, -1.0f, 0.0f);

        float scale = 1.0f / radius;
        float rowStep = kPi / (param_2 + 2);
        float columnStep = 2.0 * kPi / param_3;
        float rowAngle = rowStep;
        int vertex = 1;
        for (int row = 0; row <= param_2; row++) {
            float y = (float)sin((double)rowAngle) * radius;
            float ring = (float)fn_00737fa4((double)rowAngle) * radius;
            float columnAngle = 0.0f;
            for (int column = 0; column < param_3; column++) {
                float x = (float)fn_00737fa4((double)columnAngle) * ring;
                float z = (float)sin((double)columnAngle) * ring;
                tPoint3 &point = field_0x04[vertex];
                point.mSet(x * param_4.x, y * param_4.y, z * param_4.z);
                tPoint3 &normal = normals[vertex];
                normal.mSet(x * scale, y * scale, z * scale);
                columnAngle += columnStep;
                vertex++;
            }
            rowAngle += rowStep;
        }

        fn_0040f15a_Corner *corners;
        for (int i = 0; i < param_3; i++) {
            corners = field_0x10_faces[i]->field_0x18;
            corners[0].field_0x00 = (i + 1) % param_3 + 1;
            corners[0].field_0x10 = (float)(i + 1) / (float)param_3 * param_5;
            corners[0].field_0x14 = 1.0f / (float)rows * param_5;
            corners[1].field_0x00 = i + 1;
            corners[1].field_0x10 = (float)i / (float)param_3 * param_5;
            corners[1].field_0x14 = 1.0f / (float)rows * param_5;
            corners[2].field_0x00 = 0;
            corners[2].field_0x10 = i < param_3 / 2 ? 0.0f : param_5;
            corners[2].field_0x14 = 0.0f;

            corners = field_0x10_faces[faces - param_3 + i]->field_0x18;
            corners[0].field_0x00 = vertices - (i + 1) % param_3 - 2;
            corners[0].field_0x10 = (float)(i + 1) / (float)param_3 * param_5;
            corners[0].field_0x14 = (1.0f - 1.0f / (float)rows) * param_5;
            corners[1].field_0x00 = vertices - i - 2;
            corners[1].field_0x10 = (float)i / (float)param_3 * param_5;
            corners[1].field_0x14 = (1.0f - 1.0f / (float)rows) * param_5;
            corners[2].field_0x00 = vertices - 1;
            corners[2].field_0x10 = i < param_3 / 2 ? 0.0f : param_5;
            corners[2].field_0x14 = param_5;
        }

        int index = param_3;
        int base = 1;
        for (int band = 0; band < param_2; band++) {
            for (int j = 0; j < param_3; j++) {
                corners = field_0x10_faces[index]->field_0x18;
                corners[0].field_0x00 = base + (param_3 + (j + 1) % param_3);
                corners[0].field_0x10 = (float)(j + 1) / (float)param_3 * param_5;
                corners[0].field_0x14 = (float)(band + 2) / (float)rows * param_5;
                corners[1].field_0x00 = j + param_3 + base;
                corners[1].field_0x10 = (float)j / (float)param_3 * param_5;
                corners[1].field_0x14 = (float)(band + 2) / (float)rows * param_5;
                corners[2].field_0x00 = j + base;
                corners[2].field_0x10 = (float)j / (float)param_3 * param_5;
                corners[2].field_0x14 = (float)(band + 1) / (float)rows * param_5;

                fn_0040f15a_Corner *others = field_0x10_faces[index + 1]->field_0x18;
                index += 2;
                others[0].field_0x10 = (float)(j + 1) / (float)param_3 * param_5;
                others[0].field_0x00 = corners[0].field_0x00;
                others[0].field_0x14 = (float)(band + 2) / (float)rows * param_5;
                others[1].field_0x00 = corners[2].field_0x00;
                others[1].field_0x10 = (float)j / (float)param_3 * param_5;
                others[1].field_0x14 = (float)(band + 1) / (float)rows * param_5;
                others[2].field_0x00 = (j + 1) % param_3 + base;
                others[2].field_0x10 = (float)(j + 1) / (float)param_3 * param_5;
                others[2].field_0x14 = (float)(band + 1) / (float)rows * param_5;
            }
            base += param_3;
        }

        for (int k = 0; k < field_c; k++) {
            fn_0040f15a_Face *face = field_0x10_faces[k];
            tPoint3 *a = &field_0x04[face->field_0x18[0].field_0x00];
            tPoint3 *b = &field_0x04[face->field_0x18[1].field_0x00];
            tPoint3 *c = &field_0x04[face->field_0x18[2].field_0x00];
            face->field_0x08 = (*c - *a) % (*b - *a);
            face->field_0x08.mNormalize();
        }

        unsigned short *counts = new unsigned short[vertices];
        for (int m = 0; m < vertices; m++) {
            counts[m] = 0;
            normals[m].mSet(0.0f, 0.0f, 0.0f);
        }
        for (int n = 0; n < field_c; n++) {
            fn_0040f15a_Face *face = field_0x10_faces[n];
            fn_0040f15a_Corner *corners = face->field_0x18;
            for (int j = 0; j < 3; j++) {
                int corner = corners[j].field_0x00;
                normals[corner] += face->field_0x08;
                counts[corner]++;
            }
        }
        for (int p = 0; p < vertices; p++) {
            if (counts[p] > 1) {
                normals[p] /= (float)counts[p];
            }
        }
        delete[] counts;
        for (int q = 0; q < field_c; q++) {
            fn_0040f15a_Corner *corners = field_0x10_faces[q]->field_0x18;
            for (int j = 0; j < 3; j++) {
                corners[j].field_0x04 = normals[corners[j].field_0x00];
            }
        }
        delete[] normals;
        return true;
    }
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
void tSphere::vfunction4(fn_0040f87f_Target *param_1)
{
    if (field_4 != 0 && param_1 != 0) {
        param_1->vfunction80(&field_14);
        param_1->vfunction79(field_8, field_4);
        param_1->vfunction81(field_c, field_10, 1);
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
