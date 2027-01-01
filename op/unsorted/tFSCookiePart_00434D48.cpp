// Unit:      unsorted/tFSCookiePart_00434D48.cpp
// Functions: 0x00434d48 to 0x00434d52, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include "Tiger/tFSCookiePart.h"

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x00434d32
void fn_00434d32()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the file system cookie part at 0x00905b00; its name is not known.
// FUNCTION: STARFLEETOP 0x00434d48
tFSCookiePart g_00905b00;

// FUNCTION: STARFLEETOP 0x00434d52 ??0tFSCookiePart@@QAE@XZ
