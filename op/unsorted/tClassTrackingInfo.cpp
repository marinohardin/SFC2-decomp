// tClassTrackingInfo.cpp: the construction and one virtual of Tiger's per-class audio tracking
// record (class name from the exe's RTTI; original file unknown).

#include "Tiger/taudiopriority.h"

// FUNCTION: STARFLEETOP 0x0043598b
tClassTrackingInfo::tClassTrackingInfo( void )
	: f20( 0 )
{
}

// HYPOTHESIS: slot 4 of the vtable at 0x0079923c, the header's unnamed truth value.
// MATCH-ONLY: the conditional; a plain comparison makes VC6 zero eax first.
// FUNCTION: STARFLEETOP 0x0043599f
bool tClassTrackingInfo::vfunction4( void )
{
	return f20 == 0 ? true : false;
}
