#include "Common/DynamicAllocator.h"

class tShip;

// The initializer calls the tShip allocator constructor at 0x005467d7.
// FUNCTION: STARFLEETOP 0x0054572d
// FUNCTION: STARFLEETOP 0x00545721
// FUNCTION: STARFLEETOP 0x00545717
tClassAllocator<tShip> g_00c384d8;
