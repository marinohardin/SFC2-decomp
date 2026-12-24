#include "unsorted/tStatTracker.h"
// The classes are in unsorted/tStatTracker.h; empty lines keep the line numbers.





















class tServerStats
{
public:
	tServerStats();
	virtual ~tServerStats();

	tStatCounter<long> field_4;
};

// FUNCTION: STARFLEETOP 0x005d49ad
tServerStats::tServerStats()
{
	field_4 = tStatTracker::Instance()->GetCounter32( "PlayerCount" );
}

// FUNCTION: STARFLEETOP 0x005d4a4f
// FUNCTION: STARFLEETOP 0x005d4a6b
tServerStats::~tServerStats()
{
}
