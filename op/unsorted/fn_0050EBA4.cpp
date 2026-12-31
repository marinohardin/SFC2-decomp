// Unit:      unsorted/fn_0050EBA4.cpp
// Functions: 0x0050eba4 to 0x0050ebc4, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSndMgr_Miles.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the sound manager at 0x00969340, whose address the pointer at 0x0084b47c takes.
// FUNCTION: STARFLEETOP 0x0050eba4
tSndMgr_Miles g_00969340;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0050ebba is not defined in a unit yet.
void fn_0050ebba();

// FUNCTION: STARFLEETOP 0x0050ebae
void fn_0050ebae()
{
	atexit(fn_0050ebba);
}

// HYPOTHESIS: the atexit destructor that 0x0050ebae registers, written as a function of its own.
// FUNCTION: STARFLEETOP 0x0050ebba
void fn_0050ebba()
{
	g_00969340.tSndMgr_Miles::~tSndMgr_Miles();
}

class fn_0084b47c_type;
extern fn_0084b47c_type* g_0084b47c;

// FUNCTION: STARFLEETOP 0x0050ebc4
void fn_0050ebc4()
{
	g_0084b47c = (fn_0084b47c_type*)&g_00969340;
}
