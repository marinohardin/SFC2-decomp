// Unit:      unsorted/fn_00439AFA.cpp
// Functions: 0x00439afa to 0x00439afa, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <string>
#include "unsorted/fn_004e2b02_ship_type.h"

#include "unsorted/fn_00439afa_Object.h"














// HYPOTHESIS: a global tMatrix at 0x0090b0c0; its name is not known.
// FUNCTION: STARFLEETOP 0x00439ad7
// FUNCTION: STARFLEETOP 0x00439ae8
tMatrix g_0090b0c0;

// FUNCTION: STARFLEETOP 0x00439afa
fn_00439afa_Object::fn_00439afa_Object(fn_004e2b02_ship_type *param_1)
{
    field_00 = 0.0f;
    field_04 = 0.0f;
    field_08 = 0.0f;
    field_0c = 0.0f;
    field_10 = param_1->field_ad4->vfunction87()->vfunction11();
    field_18 = param_1->field_87d;
}
