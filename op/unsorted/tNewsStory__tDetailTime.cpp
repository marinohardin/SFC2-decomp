//	tNewsStory__tDetailTime.cpp: tNewsStory::tDetailTime, the time detail of a news story.

#include "unsorted/tNewsStory.h"

// FUNCTION: STARFLEETOP 0x005468f7
tNewsStory::tDetailTime::tDetailTime()
	: nDataStore::tStreamable( 0 )
{
	fField0C = 0;
	fField10 = 0;
}

// FUNCTION: STARFLEETOP 0x0054692f
tNewsStory::tDetailTime::tDetailTime( long field0C, long field10 )
	: nDataStore::tStreamable( 0 )
{
	fField0C = field0C;
	fField10 = field10;
}

// FUNCTION: STARFLEETOP 0x00546913
// FUNCTION: STARFLEETOP 0x00546953
tNewsStory::tDetailTime::~tDetailTime()
{
}

// FUNCTION: STARFLEETOP 0x0054745f
tNewsStory::tDetailTime tNewsStory::fn_0054745f() const
{
	return fDetailTime;
}