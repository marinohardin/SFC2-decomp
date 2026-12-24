// Unit:      unsorted/fn_005DC000.cpp
// Functions: 0x005dc040 to 0x005dc621, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "unsorted/tCampaignInfo.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a 4-byte key and a tCampaignInfo, as a tree's value.
struct fn_005dc089_value
{
	long m_00;
	tCampaignInfo m_04;
};

// HYPOTHESIS: the library's construct helper held out of line for this value, as 0x005a2162.
// FUNCTION: STARFLEETOP 0x005dc089
void fn_005dc089(fn_005dc089_value* dest, const fn_005dc089_value& src)
{
	new ((void*)dest) fn_005dc089_value(src);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005dc0ff
void fn_005dc0ff()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005dc10b
void fn_005dc10b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005dc117
void fn_005dc117()
{
	atexit(fn_004bd431);
}

// The implicit copy constructor of the value above.
// FUNCTION: STARFLEETOP 0x005dc2a9 ??0fn_005dc089_value@@QAE@ABU0@@Z

// MATCH-ONLY: with inline expansion off, makes this unit emit the constructor above. Not a
// function of the original.
#pragma inline_depth( 0 )
void fn_emit_fn_005dc089_value(void* dest, const fn_005dc089_value& src)
{
	new (dest) fn_005dc089_value(src);
}
#pragma inline_depth()
