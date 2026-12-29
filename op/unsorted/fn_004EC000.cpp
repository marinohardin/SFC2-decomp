// Unit:      unsorted/fn_004EC000.cpp
// Functions: 0x004ec1eb to 0x004ec26a, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSphere.h"
#include "unsorted/tPrimitiveSphere.h"

// HYPOTHESIS: the sphere every ADD blast draws; its name is not known.
// FUNCTION: STARFLEETOP 0x004ec243
// FUNCTION: STARFLEETOP 0x004ec239
tPrimitiveSphere g_0092f2d0;

// FUNCTION: STARFLEETOP 0x004ec26a
tSphere::~tSphere()
{
    vfunction3();
}
