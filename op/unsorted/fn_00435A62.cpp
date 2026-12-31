// Unit:      unsorted/fn_00435A62.cpp
// Functions: 0x00435a62 to 0x00435b29, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "unsorted/twView3DMgrDLL.h"
#include "Tiger/tgStrMgr.h"
#include "Tiger/tsndmgr.h"
#include "unsorted/tApplication.h"

class tAudioPriorityManagerPart;
extern tAudioPriorityManagerPart g_00901700;

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_009016f8_Answer
{
public:
	g_009016f8_Answer() { value = ((tApplication *)&g_00901700)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435a7d
g_009016f8_Answer g_009016f8;

// HYPOTHESIS: the global's name is unknown; its class is the one whose constructor it calls.
// FUNCTION: STARFLEETOP 0x00435aad
// FUNCTION: STARFLEETOP 0x00435aa1
// FUNCTION: STARFLEETOP 0x00435a97
tBasicSoundFileManager g_008ff178;

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_008ff174_Answer
{
public:
	g_008ff174_Answer() { value = ((tApplication *)&g_008ff178)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435abc
g_008ff174_Answer g_008ff174;

// FUNCTION: STARFLEETOP 0x00435aec
// FUNCTION: STARFLEETOP 0x00435ae0
// FUNCTION: STARFLEETOP 0x00435ad6
twView3DMgrDLL g_008ff168;


// The constructor of the global above: it stores the vftable of twView3DMgrDLL.
// FUNCTION: STARFLEETOP 0x00435af6
twView3DMgrDLL::twView3DMgrDLL()
{
}

// MATCH-ONLY: the value is set by an inline constructor, as a definition with a constant
// initializer is stored in the image and has no startup code.
class g_008ff160_Flag
{
public:
	g_008ff160_Flag() { value = true; }
	bool value;
};

// HYPOTHESIS: a flag set at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435b0d
g_008ff160_Flag g_008ff160;

// HYPOTHESIS: the global's name is unknown; its class is the one whose constructor it calls.
// FUNCTION: STARFLEETOP 0x00435b35
// FUNCTION: STARFLEETOP 0x00435b29
// FUNCTION: STARFLEETOP 0x00435b1f
tgStrManager g_008ff110;
