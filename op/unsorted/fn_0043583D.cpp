// Unit:      unsorted/fn_0043583D.cpp
// Functions: 0x0043583d to 0x0043590b, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "unsorted/tChannelGroupManagerPart.h"
#include "Tiger/twSoundPart.h"
#include "Tiger/tAudioFile.h"
#include "Tiger/taudiopriority.h"
#include "unsorted/tSafeArray_tClassTrackingInfo.h"

extern "C" int atexit(void (*func)(void));

// FUNCTION: STARFLEETOP 0x00435848
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* twSoundPart::scalar_deleting_destructor(unsigned char flags)
{
	this->twSoundPart::~twSoundPart();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// HYPOTHESIS: the global tAudioFileInfoPart at 0x00903b70; its name is not known.
// FUNCTION: STARFLEETOP 0x00435883
tAudioFileInfoPart g_00903b70;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435899 is not defined in a unit yet.
void fn_00435899();

// FUNCTION: STARFLEETOP 0x0043588d
void fn_0043588d()
{
	atexit(fn_00435899);
}

// HYPOTHESIS: the global tChannelGroupManagerPart at 0x00903b40; its name is not known.
// FUNCTION: STARFLEETOP 0x004358d8
// FUNCTION: STARFLEETOP 0x004358cc
// FUNCTION: STARFLEETOP 0x004358c2
tChannelGroupManagerPart g_00903b40;

// HYPOTHESIS: the global tAudioPriorityManagerPart at 0x00901700; its name is not known.
// FUNCTION: STARFLEETOP 0x00435901
tAudioPriorityManagerPart g_00901700;

// FUNCTION: STARFLEETOP 0x0043590b
tAudioPriorityManagerPart::tAudioPriorityManagerPart( void )
{
	f10 = 0;
	f14 = 0;
	f2438 = 0;
	f18.f18 = 0;
}
