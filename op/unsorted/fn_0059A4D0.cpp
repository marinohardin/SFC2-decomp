// Unit:      unsorted/fn_0059A4D0.cpp
// Functions: 0x0059a4d0 to 0x0059a503, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0059a4ba _$E16
fn_004bd431_Object g_0059a4ba_object;

// HYPOTHESIS: a global std::string at 0x00c387e8; its name is not known.
// FUNCTION: STARFLEETOP 0x0059a50f
// FUNCTION: STARFLEETOP 0x0059a503
// FUNCTION: STARFLEETOP 0x0059a4d0
std::string g_00c387e8 = "CharacterLogOnRelayNameC";
