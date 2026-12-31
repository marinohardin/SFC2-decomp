// Unit:      unsorted/fn_0070E300.cpp
// Functions: 0x0070e300 to 0x0070e300, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include <windows.h>

#include "Common/Thread/ThreadEvent.h"
#include "Common/Thread/WaitForObject.h"

// HYPOTHESIS: waits for a list of events, 64 at a time; no caller is known, so the element type is read from
// the handle conversion it calls. A wait that fails leaves the loop and is made once more, as in the original.
// HYPOTHESIS: every byte agrees; the difference is the name of tResult's default constructor (0x0070e240), a
// body the linker folded, which the evidence knows first as tString::iterator's.
// FUNCTION: STARFLEETOP 0x0070e300
tWaitForObject::tResult fn_0070e300( std::vector< tThreadEvent* > events, bool waitForAll, int32u timeout )
{
	HANDLE handles[ MAXIMUM_WAIT_OBJECTS ];
	int32u count = 0;
	tWaitForObject::tResult result;

	for( std::vector< tThreadEvent* >::iterator i = events.begin(); i != events.end(); ++i )
	{
		handles[ count ] = **i;
		++count;
		if( count == MAXIMUM_WAIT_OBJECTS )
		{
			tWaitForObject::tResult waited( WaitForMultipleObjects( count, handles, waitForAll, timeout ) );
			result = waited;
			if( !waited.Ready() )
				break;
			count = 0;
		}
	}

	// MATCH-ONLY: a block of its own, so that this result shares its stack slot with the one in the loop.
	{
		tWaitForObject::tResult waited( WaitForMultipleObjects( count, handles, waitForAll, timeout ) );
		result = waited;
		return waited;
	}
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070e440
void fn_0070e440()
{
	atexit(fn_004bd431);
}
