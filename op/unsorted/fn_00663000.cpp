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

// FUNCTION: STARFLEETOP 0x00663210
template <>
void tSafeArray<tClassTrackingInfo>::mRemoveItemAtThisIndex( unsigned long index )
{
	mClearItem( index );
}

// FUNCTION: STARFLEETOP 0x00663250
template <>
unsigned long tSafeArray<tClassTrackingInfo>::mGetNextItemIndex( unsigned long index )
{
	if ( f0c )
	{
		for ( unsigned long i = ( index & 0xffff ) + 1; i < f10; i++ )
		{
			// MATCH-ONLY: the body of mGetIndexFromRealIndex (0x006632a0), which the original
			// inlines here; VC6 calls the specialisation below instead, as it is defined later.
			if ( f04[i] )
			{
				if ( i >= f10 )
					return 0;
				return ( f08[i] << 16 ) + i;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006632a0
template <>
unsigned long tSafeArray<tClassTrackingInfo>::mGetIndexFromRealIndex( unsigned long index )
{
	if ( index >= f10 )
		return 0;
	return ( f08[index] << 16 ) + index;
}
