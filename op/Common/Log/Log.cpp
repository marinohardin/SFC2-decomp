// Unit:      Common/Log/Log.cpp
// Functions: 0x0070ff30 to 0x00710cc0, 12 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#include "Common/Log/Log.h"

namespace nLog
{

// FUNCTION: STARFLEETOP 0x007102b0
tLog* tLog::Instance()
{
	if( fLog == 0 )
	{
		fLog = new tLog;
	}

	return fLog;
}

}
