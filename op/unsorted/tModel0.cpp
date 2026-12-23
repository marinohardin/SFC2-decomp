// Unit:      unsorted/tModel0.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// The classes are in unsorted/tModel0.h and unsorted/t3DModel.h; empty lines keep the line numbers.
#include "unsorted/tModel0.h"








#include "unsorted/fn_008cc620_object.h"
// HYPOTHESIS: three sets (ship, starbase, organic) of light, medium and heavy damage; the first
// table has the "SI" textures. The 0x24 bytes between the two addresses fit nine handles.
extern long g_008f57f8[3][3];
extern long g_008f581c[3][3];
extern bool g_008f5884;	// the damage textures are loaded
// FUNCTION: STARFLEETOP 0x0042def5
tModel0::tModel0()
{
	if( !g_008f5884 )
	{
		g_008f581c[0][0] = g_008cc620->vfunction2( "assets/textures/light damage.bmp", 1, 1, 0 );
		g_008f581c[0][1] = g_008cc620->vfunction2( "assets/textures/medium damage.bmp", 1, 1, 0 );
		g_008f581c[0][2] = g_008cc620->vfunction2( "assets/textures/heavy damage.bmp", 1, 1, 0 );
		g_008f57f8[0][0] = g_008cc620->vfunction2( "assets/textures/light damage si.bmp", 1, 1, 0 );
		g_008f57f8[0][1] = g_008cc620->vfunction2( "assets/textures/medium damage si.bmp", 1, 1, 0 );
		g_008f57f8[0][2] = g_008cc620->vfunction2( "assets/textures/heavy damage si.bmp", 1, 1, 0 );
		g_008f581c[1][0] = g_008cc620->vfunction2( "assets/textures/starbase damage light.bmp", 1, 1, 0 );
		g_008f581c[1][1] = g_008cc620->vfunction2( "assets/textures/starbase damage medium.bmp", 1, 1, 0 );
		g_008f581c[1][2] = g_008cc620->vfunction2( "assets/textures/starbase damage heavy.bmp", 1, 1, 0 );
		g_008f57f8[1][0] = g_008cc620->vfunction2( "assets/textures/starbase damage lightSI.bmp", 1, 1, 0 );
		g_008f57f8[1][1] = g_008cc620->vfunction2( "assets/textures/starbase damage mediumSI.bmp", 1, 1, 0 );
		g_008f57f8[1][2] = g_008cc620->vfunction2( "assets/textures/starbase damage heavySI.bmp", 1, 1, 0 );
		g_008f581c[2][0] = g_008cc620->vfunction2( "assets/textures/organic damage light.bmp", 1, 1, 0 );
		g_008f581c[2][1] = g_008cc620->vfunction2( "assets/textures/organic damage medium.bmp", 1, 1, 0 );
		g_008f581c[2][2] = g_008cc620->vfunction2( "assets/textures/organic damage heavy.bmp", 1, 1, 0 );
		g_008f57f8[2][0] = g_008cc620->vfunction2( "assets/textures/organic damage lightSI.bmp", 1, 1, 0 );
		g_008f57f8[2][1] = g_008cc620->vfunction2( "assets/textures/organic damage mediumSI.bmp", 1, 1, 0 );
		g_008f57f8[2][2] = g_008cc620->vfunction2( "assets/textures/organic damage heavySI.bmp", 1, 1, 0 );
		g_008f5884 = true;
	}
	field_08 = 0;
	field_0c = 0;
	field_10 = 0;
	field_14 = 0;
	field_18 = 0;
	field_1c = 0;
	field_20 = 0;
	field_24 = 0.0f;
	field_28 = 0.0f;
	field_04 = 0;
}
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
