// Unit:      unsorted/fn_0051A96A.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

void __stdcall fn_005248bf(float, float);

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e610; its name is not known.
// FUNCTION: STARFLEETOP 0x0051a947
// FUNCTION: STARFLEETOP 0x0051a958
g_0096d858_Owner g_0096e610;

#include "unsorted/fn_0051a96a_Holder.h"








// FUNCTION: STARFLEETOP 0x0051a96a
fn_0051a96a_Holder::fn_0051a96a_Holder(long a, float b, float c)
{
    fn_005248bf(b, c);
    m8 = 0;
    m4 = a;
}

// HYPOTHESIS: the six arcs, in degrees; the name is not known. The macro is there because the
// manifest tool reads a definition only when its line holds no parenthesis.
#define g_0096e5c8_VALUE { fn_0051a96a_Holder(0, 330.0f, 30.0f), \
    fn_0051a96a_Holder(5, 30.0f, 90.0f), fn_0051a96a_Holder(4, 90.0f, 150.0f), \
    fn_0051a96a_Holder(3, 150.0f, 210.0f), fn_0051a96a_Holder(2, 210.0f, 270.0f), \
    fn_0051a96a_Holder(1, 270.0f, 330.0f) }
// FUNCTION: STARFLEETOP 0x0051a998
fn_0051a96a_Holder g_0096e5c8[6] = g_0096e5c8_VALUE;
