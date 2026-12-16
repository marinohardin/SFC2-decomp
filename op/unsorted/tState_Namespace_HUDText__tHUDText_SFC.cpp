// Unit:      unsorted/tState_Namespace_HUDText__tHUDText_SFC.cpp
// Functions: 0x0050a321 to 0x0050a360, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHUDText_SFC.h"
#include "unsorted/tGLPixFmt.h"

// HYPOTHESIS: the SDK library's surface (vftable 0x007b91c0). It has no header in op/ yet;
// slots 3, 7, 8, 10 and 11 are named after tDDSurface's and tSysMemSurf's library symbols,
// the others only hold their places.
class tGLSurface
{
public:
	virtual ~tGLSurface();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual const tGLPixFmt& mGetPixFmt();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual unsigned char mLock();
	virtual unsigned char mUnlock();
	virtual void vfunction10();
	virtual long mGetPitch();
	virtual void* mGetBitsPtr();
};

using namespace tState_Namespace_HUDText;

// FUNCTION: STARFLEETOP 0x0050a321
tHUDText_SFC::tHUDText_SFC()
{
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_2c = 0;
    field_28 = 0;
}

// HYPOTHESIS: the destructor differs only in the base destructor, which the original inlined and
// this build calls (tHUDText_Base defines it out of line, in its own unit).
// FUNCTION: STARFLEETOP 0x0050a344
// FUNCTION: STARFLEETOP 0x0050a360
tHUDText_SFC::~tHUDText_SFC()
{
    if (field_2c)
    {
        field_2c->vfunction11();
    }
    while (field_4 != 0)
    {
        fn_0050b4d9();
    }
}

// FUNCTION: STARFLEETOP 0x0050a419
void tHUDText_SFC::vfunction5(tGLSurface* surface)
{
    if (fn_0050a3cd() && field_4 != 0)
    {
        if (surface->mLock())
        {
            field_1c = surface->mGetPixFmt().field_0038;
            field_20 = surface->mGetPitch();
            field_24 = surface->mGetBitsPtr();
            long spacing = field_2c->vfunction5() / 3;
            long x = field_c;
            long y = field_10;
            // HYPOTHESIS: a line keeps the next line at +0x0 and its height at +0xc.
            for (long* line = (long*)field_4; line != 0 && line[3] + y < field_18; line = (long*)line[0])
            {
                if (line[3] + y >= field_10)
                {
                    fn_0050a4d2(surface, x, y, line);
                }
                y += line[3] + spacing;
                if (y >= field_18)
                {
                    break;
                }
            }
            surface->mUnlock();
        }
    }
}

// FUNCTION: STARFLEETOP 0x0050a60c
void tHUDText_SFC::vfunction4(short* param_1, long param_2)
{
    if (param_1 != 0)
    {
        long length = 0;
        for (short* p = param_1; *p != 0; p++)
        {
            length++;
        }
        short* text = new short[length + 1];
        if (text != 0)
        {
            for (long i = 0; i < length; i++)
            {
                text[i] = param_1[i];
            }
            text[length] = 0;
            fn_0050a552(length, text, param_2);
        }
    }
}

// FUNCTION: STARFLEETOP 0x0050a66f
void tHUDText_SFC::vfunction3(char* param_1, long param_2)
{
    if (param_1 != 0)
    {
        long length = 0;
        for (char* p = param_1; *p != 0; p++)
        {
            length++;
        }
        short* text = new short[length + 1];
        if (text != 0)
        {
            for (long i = 0; i < length; i++)
            {
                text[i] = param_1[i];
            }
            text[length] = 0;
            fn_0050a552(length, text, param_2);
        }
    }
}

// FUNCTION: STARFLEETOP 0x0050b3c8
void tHUDText_SFC::vfunction2()
{
    while (field_4 != 0)
    {
        fn_0050b4d9();
    }
}

// FUNCTION: STARFLEETOP 0x0050b659
void tHUDText_SFC::vfunction6(long param_1, long param_2, long param_3, long param_4)
{
    field_c = param_1;
    field_10 = param_2;
    field_14 = param_3;
    field_18 = param_4;
}
