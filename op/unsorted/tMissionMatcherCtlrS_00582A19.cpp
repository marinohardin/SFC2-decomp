// Unit:      unsorted/tMissionMatcherCtlrS_00582A19.cpp
// Functions: 0x00582a19 to 0x00582a19, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionMatcherCtlrS.h"

tThreadState *fn_005d4c97();

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00582a0d _$E25
fn_004bd431_Object g_00582a0d_object;

// FUNCTION: STARFLEETOP 0x00582a19
tMissionMatcherCtlrS::tMissionMatcherCtlrS()
	: field_08( fn_005d4c97()->DefaultThreadObjectUse() ),
	  field_224( new tCampaignInfo )
{
}
