// Unit:      unsorted/fn_0057FA67.cpp
// Functions: 0x0057fa67 to 0x0057fa9a, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004bd431_Object.h"
#include "unsorted/g_00c38790_Owner.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0057fa51 _$E17
fn_004bd431_Object g_0057fa51_object;

// HYPOTHESIS: a static std::string at 0x00c38790; its name is not known.
// FUNCTION: STARFLEETOP 0x0057faa6
// FUNCTION: STARFLEETOP 0x0057fa9a
// FUNCTION: STARFLEETOP 0x0057fa67
std::string g_00c38790_Owner::g_00c38790 = "Met_StarbaseConstruction";
