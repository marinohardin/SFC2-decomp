//	tTeamInfo_destructor.h: the one definition of tTeamInfo's destructor (0x0053d8ea).

#ifndef tTeamInfo_destructor_h
#define tTeamInfo_destructor_h 1

#include "unsorted/tMissionProfile.h"

// HYPOTHESIS: the compiler's implicit destructor, written out; unsorted/fn_0053D691.cpp compiles it, with
// the class attribute that keeps the vftable pointer out. unsorted/tTeamInfo.cpp emits the deleting
// destructor (0x0053dfc1), which calls it.
#ifndef TTEAMINFO_DESTRUCTOR_ELSEWHERE
// FUNCTION: STARFLEETOP 0x0053dfc1
// FUNCTION: STARFLEETOP 0x0053d8ea
tTeamInfo::~tTeamInfo()
{
}
#endif

#endif	// tTeamInfo_destructor_h
