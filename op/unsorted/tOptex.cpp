// Unit:      unsorted/tOptex.cpp
// Functions: 0x0070ee80 to 0x0070ee80, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"

// FUNCTION: STARFLEETOP 0x0070ee80
inline void tOptex::SetSpinCount( int32u spinCount )
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fProccessorState == kMultiProccessor )
	{
		::InterlockedExchange( (long*) &fpSharedInfo->fSpinCount, spinCount );
	}
}

// MATCH-ONLY: never called; it makes VC6 emit SetSpinCount above, which is inline as in
// Common/Thread/Optex.inl.
void (tOptex::*fn_0070ee80_use)( int32u ) = &tOptex::SetSpinCount;
