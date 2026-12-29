// Unit:      unsorted/tThreadEvent_0070E520.cpp
// Functions: 0x0070e520 to 0x0070e520, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/ThreadEvent.h"

// FUNCTION: STARFLEETOP 0x0070e520
tThreadEvent::operator tThreadEvent::tHandle()
{
	return fHandleToEvent;
}
