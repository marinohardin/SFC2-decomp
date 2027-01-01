// Unit:      unsorted/fn_00591C4D.cpp
// Functions: 0x00591c4d to 0x00591c80, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00591c37 _$E16
fn_004bd431_Object g_00591c37_object;

// HYPOTHESIS: a global std::string at 0x00c387c8; its name is not known.
// FUNCTION: STARFLEETOP 0x00591c8c
// FUNCTION: STARFLEETOP 0x00591c80
// FUNCTION: STARFLEETOP 0x00591c4d
std::string g_00c387c8 = "CharacterLogOnRelayNameC";
