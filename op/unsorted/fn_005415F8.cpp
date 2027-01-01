#include "Common/DynamicAllocator.h"

class tTurn;

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005415e2 _$E6
fn_004bd431_Object g_005415e2_object;

// Constructor at 0x005416e2 initializes the allocator at 0x00c384a8.
// FUNCTION: STARFLEETOP 0x0054160e
// FUNCTION: STARFLEETOP 0x00541602
// FUNCTION: STARFLEETOP 0x005415f8
tClassAllocator<tTurn> g_00c384a8;
