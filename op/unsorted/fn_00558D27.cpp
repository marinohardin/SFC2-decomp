//	fn_00558D27.cpp
// Evidence:  page (original file unknown)

#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: the destructor stores no vftable pointer in the original, so it may be the compiler's implicit one.
// FUNCTION: STARFLEETOP 0x00558d83
// FUNCTION: STARFLEETOP 0x00558d27
tSupplyDockInfo::~tSupplyDockInfo()
{
}
