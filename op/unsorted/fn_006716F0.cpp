// Unit:      unsorted/fn_006716F0.cpp
// Functions: 0x006716f0 to 0x00671880, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tConnector.h"
#include "unsorted/fn_004d35bf_object.h"

// The deleting destructor (0x0047f8ea) is game code (/O1), in another unit.
// FUNCTION: STARFLEETOP 0x00671710
tConnector::~tConnector()
{
	for( std::vector<fn_004d35bf_object *>::iterator it = m18.begin(); it != m18.end(); it++ )
		delete *it;
}
