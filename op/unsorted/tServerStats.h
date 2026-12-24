#ifndef tServerStats_h
#define tServerStats_h 1

#include "unsorted/tStatTracker.h"

class tServerStats
{
public:
	tServerStats();
	virtual ~tServerStats();

	tStatCounter<long> field_4;
};

#endif	// tServerStats_h
