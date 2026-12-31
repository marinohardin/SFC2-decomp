// Unit:      unsorted/fn_00435A62.cpp
// Functions: 0x00435a62 to 0x00435b29, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "unsorted/twView3DMgrDLL.h"
#include "Tiger/tgStrMgr.h"
#include "Tiger/tsndmgr.h"




extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit call for a global; neither the global nor its class is identified.
void fn_00435a6e();

// FUNCTION: STARFLEETOP 0x00435a62
void fn_00435a62()
{
	atexit(fn_00435a6e);
}

// HYPOTHESIS: the global's name is unknown; its class is the one whose constructor it calls.
// FUNCTION: STARFLEETOP 0x00435aad
// FUNCTION: STARFLEETOP 0x00435aa1
// FUNCTION: STARFLEETOP 0x00435a97
tBasicSoundFileManager g_008ff178;

// FUNCTION: STARFLEETOP 0x00435aec
// FUNCTION: STARFLEETOP 0x00435ae0
// FUNCTION: STARFLEETOP 0x00435ad6
twView3DMgrDLL g_008ff168;


// The constructor of the global above: it stores the vftable of twView3DMgrDLL.
// FUNCTION: STARFLEETOP 0x00435af6
twView3DMgrDLL::twView3DMgrDLL()
{
}

// HYPOTHESIS: the global's name is unknown; its class is the one whose constructor it calls.
// FUNCTION: STARFLEETOP 0x00435b1f
tgStrManager g_008ff110;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435b35 is not defined in a unit yet.
void fn_00435b35();

// FUNCTION: STARFLEETOP 0x00435b29
void fn_00435b29()
{
	atexit(fn_00435b35);
}
