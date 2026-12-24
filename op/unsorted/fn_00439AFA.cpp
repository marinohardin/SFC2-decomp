// Unit:      unsorted/fn_00439AFA.cpp
// Functions: 0x00439afa to 0x00439afa, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004e2b02_ship_type.h"

// HYPOTHESIS: what 0x00439afa constructs from a ship; neither its name nor what it is for is
// recovered. Members after the string, if any, and +0x14 are not known.
struct fn_00439afa_Object
{
    fn_00439afa_Object(fn_004e2b02_ship_type *param_1);

    float field_00;
    float field_04;
    float field_08;
    float field_0c;
    int field_10;
    int field_14;
    std::string field_18;
};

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
