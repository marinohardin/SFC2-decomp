// Unit:      unsorted/fn_00733000.cpp
// Functions: 0x007330b0 to 0x00733ea0, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

extern HANDLE g_00c7fe60;

// FUNCTION: STARFLEETOP 0x00733500
void fn_00733500()
{
	SetEvent(g_00c7fe60);
}
