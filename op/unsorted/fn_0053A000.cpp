#include "Common/DynamicAllocator.h"

class tPoliticalTensionMatrix;

// HYPOTHESIS: the allocator at 0x00c384a0 registers tPoliticalTensionMatrix during startup.
// FUNCTION: STARFLEETOP 0x0053ad9d
// FUNCTION: STARFLEETOP 0x0053ad91
// FUNCTION: STARFLEETOP 0x0053ad87
tClassAllocator<tPoliticalTensionMatrix> g_00c384a0;
