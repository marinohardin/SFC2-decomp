// Unit:      unsorted/fn_00663000.cpp
// Functions: 0x006631d0 to 0x006632f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tSafeArray.h"

class tClassTrackingInfo;

// HYPOTHESIS: the out-of-line lookup is the checked one of mIsValid; the generic body in
// unsorted/tChannelGroupManagerPart.h does not test for an empty slot.
// FUNCTION: STARFLEETOP 0x006631d0
template <>
tClassTrackingInfo *tSafeArray<tClassTrackingInfo>::mGetItemAtThisIndex( unsigned long index )
{
	if ( !mIsValid( index ) )
		return NULL;
	return f04[index & 0xffff];
}
