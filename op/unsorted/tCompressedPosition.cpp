//	tCompressedPosition.cpp
//

#include "unsorted/tCompressedPosition.h"

// MATCH-ONLY: only the deleting destructor is claimed. The destructor itself (0x00538bf6) compiles
// to the exe's jump to ~tStreamable and can be stacked here.
// FUNCTION: STARFLEETOP 0x00538b89
tCompressedPosition::~tCompressedPosition()
{
}
