// Unit:      unsorted/fn_006F5730.cpp
// Functions: 0x006f5730 to 0x006f5810, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "Common/DynamicAllocator.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c7f848;
extern int g_00c7f84c;

class fn_006f5800_owner
{
public:
	void fn_006f5800();
};

// FUNCTION: STARFLEETOP 0x006f5730
void tAllocatedClass::mSetAllocatorID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f5760
void fn_006f5760()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f851; its name is not known.
// FUNCTION: STARFLEETOP 0x006f57a0
// FUNCTION: STARFLEETOP 0x006f5790
// FUNCTION: STARFLEETOP 0x006f5780
fn_0074d41f_Object g_00c7f851;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f850; its name is not known.
// FUNCTION: STARFLEETOP 0x006f57e0
// FUNCTION: STARFLEETOP 0x006f57d0
// FUNCTION: STARFLEETOP 0x006f57c0
fn_0074d8ad_Object g_00c7f850;

// FUNCTION: STARFLEETOP 0x006f5800
void fn_006f5800_owner::fn_006f5800()
{
	g_00c7f848 = 0;
	g_00c7f84c = 0;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006f5820 is not defined in a unit yet.
void fn_006f5820();

// FUNCTION: STARFLEETOP 0x006f5810
void fn_006f5810()
{
	atexit(fn_006f5820);
}
