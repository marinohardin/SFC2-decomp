// Unit:      unsorted/fn_0044E000.cpp
// Functions: 0x0044e236 to 0x0044e547, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tOfficerSystem.h"

// HYPOTHESIS: a global tMatrix at 0x0090b4c8; its name is not known.
// FUNCTION: STARFLEETOP 0x0044e213
// FUNCTION: STARFLEETOP 0x0044e224
tMatrix g_0090b4c8;

// The class is in unsorted/tOfficerSystem.h; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x0044e547
void tOfficerSystem::vfunction100(long param_1)
{
    field_80 = param_1;
}
