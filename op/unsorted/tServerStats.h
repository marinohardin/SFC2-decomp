#ifndef tServerStats_h
#define tServerStats_h 1

#include "unsorted/tStatTracker.h"

class tServerStats
{
public:
	tServerStats();
	virtual ~tServerStats();
	// HYPOTHESIS: returns a copy of the counter; the class is that of the unit before 0x005d4a81.
	tStatCounter<long> fn_005d4a81();

	tStatCounter<long> field_4;
};

#endif	// tServerStats_h
