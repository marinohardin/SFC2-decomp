// Unit:      unsorted/tStatTracker.cpp
// Functions: 0x0070f370 to 0x0070f370, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tStatTracker.h"

// FUNCTION: STARFLEETOP 0x0070f370
tStatTracker* tStatTracker::Instance()
{
	if( fStatTracker.get() == 0 )
		fStatTracker = std::auto_ptr<tStatTracker>( new tStatTracker );
	return fStatTracker.get();
}
