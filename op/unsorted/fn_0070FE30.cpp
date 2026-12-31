// Unit:      unsorted/fn_0070FE30.cpp
// Functions: 0x0070fe30 to 0x0070fee0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include <ios>
#include "unsorted/fn_0074d41f_Object.h"

#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/Log/Log.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0070fe50 is not defined in a unit yet.
void fn_0070fe50();

// HYPOTHESIS: a global of an unnamed class at 0x00c7fcd9; its name is not known.
// FUNCTION: STARFLEETOP 0x0070fe30
fn_0074d41f_Object g_00c7fcd9;

// FUNCTION: STARFLEETOP 0x0070fe40
void fn_0070fe40()
{
	atexit(fn_0070fe50);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7fcd9; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x0070fe50
void fn_0070fe50()
{
	((std::ios_base::Init*)&g_00c7fcd9)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fcd8; its name is not known.
// FUNCTION: STARFLEETOP 0x0070fe90
// FUNCTION: STARFLEETOP 0x0070fe80
// FUNCTION: STARFLEETOP 0x0070fe70
fn_0074d8ad_Object g_00c7fcd8;

// FUNCTION: STARFLEETOP 0x0070fee0
// FUNCTION: STARFLEETOP 0x0070fed0
// FUNCTION: STARFLEETOP 0x0070feb0
tCleanupGlobalPointer< nLog::tLog > nLog::tLog::fCleanupSingletion = &nLog::tLog::fLog;
