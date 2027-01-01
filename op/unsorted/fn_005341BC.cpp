// Unit:      unsorted/fn_005341BC.cpp
// Functions: 0x005341bc to 0x00534283, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/fn_00534212_Object.h"
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00534199
void fn_00534199()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x005341aa
tMatrix g_00c2f3b0;












































// FUNCTION: STARFLEETOP 0x005341bc
fn_005341bc_Object::fn_005341bc_Object(float a, float b, float c, float d, float e, float f)
{
    m_00 = a;
    m_04 = b;
    m_08 = c;
    m_0c = d;
    m_10 = e;
    m_14 = f;
}

// HYPOTHESIS: a setter of the same six floats; the symbol table gives no class for it. It takes
// the object by value: its caller 0x00534283 copies the 24 bytes onto the stack as one block.
// FUNCTION: STARFLEETOP 0x005341e8
void fn_005341bc_Object::fn_005341e8(fn_005341bc_Object a)
{
    m_00 = a.m_00;
    m_04 = a.m_04;
    m_08 = a.m_08;
    m_0c = a.m_0c;
    m_10 = a.m_10;
    m_14 = a.m_14;
}

// FUNCTION: STARFLEETOP 0x00534212
fn_00534212_Object::fn_00534212_Object(long a, short b, short c, long d)
{
    m_c00 = a;
    m_c08 = d;
    m_c04.x = b;
    m_c04.y = c;
}

// HYPOTHESIS: copies another whole object, passed by value, into this one. The test of this is
// in the original; it may come from an inlined helper taking the array's address.
// FUNCTION: STARFLEETOP 0x00534283
void fn_00534212_Object::fn_00534283(fn_00534212_Object other)
{
    m_c00 = other.m_c00;
    if (this != 0)
    {
        for (long i = 0; i < other.m_c00; i++)
        {
            m_000[i].fn_005341e8(other.m_000[i]);
        }
    }
    m_c04 = other.m_c04;
    m_c00 = other.m_c00;
    m_c08 = other.m_c08;
}
