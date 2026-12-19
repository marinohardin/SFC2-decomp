#include "Common/SmartPtr.h"
#include <windows.h>

// Unit:      Common/SmartPtr.cpp
// Functions: 0x00702da0 to 0x00702da0, 1 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x00702da0
void tRefCount::Release()
{
	if ( InterlockedDecrement( &fRefCount ) <= 0 )
		delete this;
}
