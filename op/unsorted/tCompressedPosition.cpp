//	tCompressedPosition.cpp
//

#include "unsorted/tCompressedPosition.h"

// MATCH-ONLY: only the deleting destructor is claimed. The destructor itself (0x00538bf6) jumps
// to ~tStreamable in the exe and to ~tHexPoint here, until the header's base is corrected.
// FUNCTION: STARFLEETOP 0x00538b89
tCompressedPosition::~tCompressedPosition()
{
}
