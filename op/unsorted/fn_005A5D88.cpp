// Unit:      unsorted/fn_005A5D88.cpp
// Functions: 0x005a5d88 to 0x005a5d88, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"
#include "unsorted/tNewsCtlrS.h"
#include "unsorted/fn_005cf073_owner.h"

#include "unsorted/fn_005a5d88_owner.h"
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a5d7c _$E22
fn_004bd431_Object g_005a5d7c_object;















// FUNCTION: STARFLEETOP 0x005a5d88
fn_005a5d88_owner::fn_005a5d88_owner() : m_d0( new tNewsCtlrS )
{
}
