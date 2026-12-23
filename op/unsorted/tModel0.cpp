// Unit:      unsorted/tModel0.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// The classes are in unsorted/tModel0.h and unsorted/t3DModel.h; empty lines keep the line numbers.
#include "unsorted/tModel0.h"








































// FUNCTION: STARFLEETOP 0x0042e141
void tModel0::fn_0042e141(unsigned int param_1)
{
    field_1c = param_1 | 0x80000000;
}

// FUNCTION: STARFLEETOP 0x0042e150
void tModel0::fn_0042e150()
{
    field_1c = 0;
}

// FUNCTION: STARFLEETOP 0x0042e155
bool tModel0::fn_0042e155(unsigned int param_1)
{
    field_04 = param_1;
    return true;
}

// FUNCTION: STARFLEETOP 0x0042e161
float tModel0::fn_0042e161()
{
    return field_24;
}

// FUNCTION: STARFLEETOP 0x0042e165
float tModel0::fn_0042e165()
{
    return field_28;
}

// FUNCTION: STARFLEETOP 0x0042e169
// FUNCTION: STARFLEETOP 0x0042e185
tModel0::~tModel0()
{
    fn_0042e1c7();
}

// FUNCTION: STARFLEETOP 0x0042e1c7
void tModel0::fn_0042e1c7()
{
    if (field_20)
    {
        delete field_20;
        field_20 = 0;
    }
    if (field_0c)
    {
        delete field_0c;
        field_0c = 0;
    }
    if (field_14)
    {
        for (unsigned int i = 0; i < field_10; i++)
        {
            if (field_14[i])
                delete field_14[i];
        }
        delete field_14;
        field_14 = 0;
    }
    if (field_18)
    {
        for (unsigned int i = 0; i < field_10; i++)
        {
            if (field_18[i])
            {
                // the polygon's corners, at +0x18
                void* corners = *(void**)((char*)field_18[i] + 0x18);
                if (corners)
                    delete corners;
                delete field_18[i];
            }
        }
        delete field_18;
        field_18 = 0;
    }
    field_08 = 0;
    field_10 = 0;
}
// FUNCTION: STARFLEETOP 0x0042e650
void tModel0::vfunction6(float param_1)
{
    if (field_08)
    {
        if (!field_20)
        {
            tPoint3* points = new tPoint3[field_08];
            if (!points)
                return;
            field_20 = field_0c;
            field_0c = points;
        }
        for (unsigned int i = 0; i < field_08; i++)
            field_0c[i] = field_20[i] * param_1;
    }
}

// FUNCTION: STARFLEETOP 0x0042ee2c
fn_0042ee2c_Object& fn_0042ee2c_Object::operator=(const fn_0042ee2c_Object& other)
{
    field_00 = other.field_00;
    field_02 = other.field_02;
    field_04 = other.field_04;
    field_08 = other.field_08;
    field_0c = other.field_0c;
    field_10 = other.field_10;
    field_14 = other.field_14;
    field_18 = other.field_18;
    return *this;
}

// FUNCTION: STARFLEETOP 0x0042ee67
unsigned int tModel0::fn_0042ee67()
{
    if (!field_2c.field_00)
        fn_0042ef28();
    return field_2c.field_08;
}
