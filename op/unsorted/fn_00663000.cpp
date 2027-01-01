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

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global tMatrix at 0x00c66a28, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006632d0
tMatrix g_00c66a28;

// The allocation lines belong to the array template's header, whose path is in the exe.
#define kArrayFile "D:\\work\\QSI\\Projects\\QSIInc\\Tiger\\tindexedarray.h"

// FUNCTION: STARFLEETOP 0x006632f0
template <>
void tSafeArray<tClassTrackingInfo>::mAddMoreRoom( long newSize )
{
	// HYPOTHESIS: 0 asks for one grow step more; any other size is rounded up to a grow step.
	if ( newSize == 0 )
		newSize = f10 + f14;
	else
	{
		newSize += f14 - 1;
		newSize -= newSize % f14;
	}

	if ( f10 == 0 )
	{
#line 713
		f04 = (tClassTrackingInfo **) BindPart( tMemoryPart )->mAllocate( newSize * sizeof( tClassTrackingInfo * ), __LINE__, kArrayFile );
		f08 = (unsigned short *) BindPart( tMemoryPart )->mAllocate( newSize * sizeof( unsigned short ), __LINE__, kArrayFile );
#line 87 "fn_00663000.cpp"
	}
	else
	{
		f04 = (tClassTrackingInfo **) BindPart( tMemoryPart )->vfunction8( f04, newSize * sizeof( tClassTrackingInfo * ) );
		f08 = (unsigned short *) BindPart( tMemoryPart )->vfunction8( f08, newSize * sizeof( unsigned short ) );
	}

	for ( ; f10 < (unsigned long) newSize; f10++ )
	{
		f04[f10] = NULL;
		f08[f10] = 1;
	}
}
