#pragma once

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the atexit destructor at 0x0060f930 tests a guard byte, so the string at 0x00c3b468 is a
// static data member; the class that holds it is not known.
class g_00c3b468_Owner
{
public:
	static fn_0060f640_str	g_00c3b468;	// the log file's name; empty for the debugger
};
