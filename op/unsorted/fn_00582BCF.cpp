// Unit:      unsorted/fn_00582BCF.cpp
// Functions: 0x00582bcf to 0x00582dfd, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The class is in unsorted/tMissionMatcherCtlrS.h; empty lines keep the line numbers.
#include "unsorted/tMissionMatcherCtlrS.h"








// FUNCTION: STARFLEETOP 0x00582bcf
void tMissionMatcherCtlrS::fn_00582bcf()
{
	tOptex::tGuard guard( &field_08 );
}
