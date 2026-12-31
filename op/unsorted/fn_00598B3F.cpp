// Unit:      unsorted/fn_00598B3F.cpp
// Functions: 0x00598b3f to 0x00598b72, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00598b29 _$E16
fn_004bd431_Object g_00598b29_object;

// HYPOTHESIS: a global std::string at 0x00c387d8; its name is not known.
// FUNCTION: STARFLEETOP 0x00598b7e
// FUNCTION: STARFLEETOP 0x00598b72
// FUNCTION: STARFLEETOP 0x00598b3f
std::string g_00c387d8 = "CharacterLogOnRelayNameC";
