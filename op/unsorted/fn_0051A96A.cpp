// Unit:      unsorted/fn_0051A96A.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

void __stdcall fn_005248bf(float, float);

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e610; its name is not known.
// FUNCTION: STARFLEETOP 0x0051a947
// FUNCTION: STARFLEETOP 0x0051a958
g_0096d858_Owner g_0096e610;

// HYPOTHESIS: the original is a constructor of a class not yet declared; written as a struct.
struct fn_0051a96a_Holder
{
    int m0;
    long m4;
    unsigned char m8;
    fn_0051a96a_Holder(long a, float b, float c);
};

// FUNCTION: STARFLEETOP 0x0051a96a
fn_0051a96a_Holder::fn_0051a96a_Holder(long a, float b, float c)
{
    fn_005248bf(b, c);
    m8 = 0;
    m4 = a;
}
