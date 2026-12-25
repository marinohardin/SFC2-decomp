// Unit:      unsorted/fn_00527000.cpp
// Functions: 0x00527908 to 0x00527c83, 16 in op/UNITS.tsv

#include "unsorted/tShipFlightPath.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_0052635d_Type.h"

// HYPOTHESIS: the element of tShipFlightPath's array; this zeroes it, with 1.0 at +0x3c.
// FUNCTION: STARFLEETOP 0x00527908
fn_00526d57_Element* fn_00526d57_Element::fn_00527908()
{
    field_0 = 0.0f;
    field_4 = 0.0f;
    field_8 = 0.0f;
    field_c = 0;
    field_10 = 0.0f;
    field_14 = 0.0f;
    field_18 = 0;
    field_1a = 0;
    field_2c = 0;
    field_30 = 0.0;
    field_3c = 1.0f;
    field_40 = 0.0f;
    field_44 = 0.0f;
    field_48 = 0.0f;
    field_4c = 0.0f;
    field_50 = 0.0f;
    return this;
}

#include "unsorted/fn_00527958_Holder.h"












// FUNCTION: STARFLEETOP 0x00527958
int* fn_00527958_Holder::fn_00527958()
{
    fn_00527972();
    return &m48;
}

// FUNCTION: STARFLEETOP 0x00527965
int* fn_00527958_Holder::fn_00527965()
{
    fn_00527972();
    return &m3c;
}

// HYPOTHESIS: this is an element of tShipFlightPath's array; +0x3c and +0x48 are its direction
// and that direction times field_10 * field_14.
// FUNCTION: STARFLEETOP 0x00527972
void fn_00527958_Holder::fn_00527972()
{
    fn_00526d57_Element* element = (fn_00526d57_Element*)this;
    short heading = element->field_18;
    if (element->field_2c != heading || element->field_14 != element->field_30
        || element->field_38 != element->field_10) {
        element->field_2c = heading;
        element->field_30 = (element->field_38 = element->field_10) * element->field_14;
        element->field_3c = Cosine(heading);
        element->field_40 = Sine(heading);
        element->field_48 = element->field_3c * element->field_30;
        element->field_4c = element->field_40 * element->field_30;
    }
}

// HYPOTHESIS: the class is unknown; only the member at +0x10 is used.
class fn_00527a2c_Holder
{
public:
    char pad[0x10];
    float m10;
    char pad2[0x20];
    int m34;
    void fn_005279d0(int a, float b);
    int fn_00527a2c(int param_1);
    float* fn_00527c51(float* param_1);
};

// HYPOTHESIS: the original returns a tPoint3 by value (the first argument here is its hidden
// return slot). The declared signature is kept because 0x00527a2c calls it this way, so this
// builds a temporary and copies it.
// FUNCTION: STARFLEETOP 0x005279d0
void fn_00527a2c_Holder::fn_005279d0(int a, float b)
{
    if (b > m10) {
        b = m10;
    }
    ((fn_00527958_Holder*)this)->fn_00527972();
    *(tPoint3*)a = *(tPoint3*)this
        + *(tPoint3*)((char*)this + 0x3c) * *(float*)((char*)this + 0x14) * b;
}

// FUNCTION: STARFLEETOP 0x00527a2c
int fn_00527a2c_Holder::fn_00527a2c(int param_1)
{
    this->fn_005279d0(param_1, m10);
    return param_1;
}

// HYPOTHESIS: the original stores the vtable after the element loop; here it is stored before it.
// FUNCTION: STARFLEETOP 0x00527a43
tShipFlightPath::tShipFlightPath(long a, long b, long c, float d)
    : field_8(0.0f), field_c(d), field_10(a), field_14(b), field_18(c), field_20(-1.0),
      field_28((long)field_38), field_2c(0), field_30(0), field_34(0)
{
    for (int i = 0; i < 24; i++) {
        field_38[i].fn_00527908();
    }
}

// HYPOTHESIS: as 0x00527a43, the vtable is stored before the element loop here.
// FUNCTION: STARFLEETOP 0x00527aa4
tShipFlightPath::tShipFlightPath(float a)
{
    field_10 = -1;
    field_8 = 0.0f;
    field_c = a;
    field_20 = -1.0;
    field_14 = 0;
    field_18 = 4;
    field_28 = (long)field_38;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    for (int i = 0; i < 24; i++) {
        field_38[i].fn_00527908();
    }
}

// HYPOTHESIS: the class is unknown; the symbol table says tSphere, which is declared only in
// unsorted/tSphere.cpp; only the pointer at +0x28 is used.
class fn_00527afe_Holder
{
public:
    char pad[0x28];
    void* m28;
    void* fn_00527afe();
};

// FUNCTION: STARFLEETOP 0x00527afe
void* fn_00527afe_Holder::fn_00527afe()
{
    return m28;
}

// HYPOTHESIS: the class is unknown; only the short at +0x30 is used.
class fn_00527b02_Holder
{
public:
    char pad[0x30];
    short m30;
    short fn_00527b02();
};

// FUNCTION: STARFLEETOP 0x00527b02
short fn_00527b02_Holder::fn_00527b02()
{
    return m30;
}

#include "unsorted/fn_00527b07_Holder.h"










// FUNCTION: STARFLEETOP 0x00527b07
void fn_00527b07_Holder::fn_00527b07(long a, long b, long c)
{
    m10 = a;
    m14 = b;
    m18 = c;
}

// FUNCTION: STARFLEETOP 0x00527b1f
char fn_0052635d_Type::fn_00527b1f(float a, float* b, float* c)
{
    char found = -1;
    float first = 0.0f;
    float last = 0.0f;
    for (unsigned char i = 0; i < m34; i++) {
        last = first + ((tShipFlightPath*)this)->field_38[i].field_10;
        if (first - 0.00001 <= a && a - 0.00001 <= last) {
            found = i;
            break;
        }
        first = last;
    }
    if (b) {
        *b = first;
    }
    if (c) {
        *c = last;
    }
    return found;
}

// FUNCTION: STARFLEETOP 0x00527ba5
void tShipFlightPath::fn_00527ba5(char index, float* start, float* end)
{
    float first = 0.0f;
    float last = 0.0f;
    for (unsigned char i = 0; i <= index; i++) {
        last = first + field_38[i].field_10;
        if (i == index) {
            break;
        }
        first = last;
    }
    if (start) {
        *start = first;
    }
    if (end) {
        *end = last;
    }
}

// HYPOTHESIS: as 0x005279d0, whose real signature returns the point, the result goes through a
// temporary here and is copied.
// FUNCTION: STARFLEETOP 0x00527bfd
tPoint3 tObject_00528ddb::fn_00527bfd(float param_1)
{
    float start;
    char index = ((fn_0052635d_Type*)this)->fn_00527b1f(param_1, &start, 0);
    if (index != -1) {
        tPoint3 point;
        ((fn_00527a2c_Holder*)((char*)this + index * 0x58 + 0x38))->fn_005279d0((int)&point, param_1 - start);
        return point;
    }
    return tPoint3(0.0f, 0.0f, 0.0f);
}

// FUNCTION: STARFLEETOP 0x00527c51
float* fn_00527a2c_Holder::fn_00527c51(float* param_1)
{
    int count = m34;
    if (count > 0) {
        // HYPOTHESIS: the last 0x58-byte element of an array following the header
        fn_00527a2c_Holder* last = (fn_00527a2c_Holder*)((char*)this + count * 0x58 - 0x20);
        last->fn_00527a2c((int)param_1);
        return param_1;
    }
    param_1[0] = 0.0f;
    param_1[1] = 0.0f;
    param_1[2] = 0.0f;
    return param_1;
}

#include "unsorted/fn_00527c83_Holder.h"










// FUNCTION: STARFLEETOP 0x00527c83
void fn_00527c83_Holder::fn_00527c83()
{
    m20 = -1.0;
    vfunction2();
}
