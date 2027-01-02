// Unit:      unsorted/fn_0043583D.cpp
// Functions: 0x0043583d to 0x0043590b, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define TWSOUNDPART_DESTRUCTOR	// MATCH-ONLY: declared, so no implicit copy of 0x0043530d is made here
#define PART_GLOBAL_OBJECT
#include "unsorted/tChannelGroupManagerPart.h"
#include "Tiger/twSoundPart.h"
#include "Tiger/tAudioFile.h"
#include "Tiger/taudiopriority.h"
#include "unsorted/tSafeArray_tClassTrackingInfo.h"
#include "unsorted/tApplication.h"

extern twSoundPart g_00903ba8;

extern "C" int atexit(void (*func)(void));

// The compiler's, with the destructor (unsorted/tDynamicMemoryFreeListViaHandles.h) expanded.
// FUNCTION: STARFLEETOP 0x004355a5 ??_GtDynamicMemoryFreeListViaHandles@@UAEPAXI@Z

// MATCH-ONLY: never called; the call kept out of line makes VC6 emit the inline destructor.
#pragma inline_depth( 0 )
void fn_emit_0043583d( tDynamicMemoryFreeListViaHandles* p )
{
	p->tDynamicMemoryFreeListViaHandles::~tDynamicMemoryFreeListViaHandles();
}
#pragma inline_depth()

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

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00903ba0_Answer
{
public:
	g_00903ba0_Answer() { value = ((tApplication *)&g_00903ba8)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435869
g_00903ba0_Answer g_00903ba0;

// HYPOTHESIS: the global tAudioFileInfoPart at 0x00903b70; its name is not known.
// FUNCTION: STARFLEETOP 0x00435899
// FUNCTION: STARFLEETOP 0x0043588d
// FUNCTION: STARFLEETOP 0x00435883
tAudioFileInfoPart g_00903b70;

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00903b6c_Answer
{
public:
	g_00903b6c_Answer() { value = ((tApplication *)&g_00903b70)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x004358a8
g_00903b6c_Answer g_00903b6c;

// HYPOTHESIS: the global tChannelGroupManagerPart at 0x00903b40; its name is not known.
// FUNCTION: STARFLEETOP 0x004358d8
// FUNCTION: STARFLEETOP 0x004358cc
// FUNCTION: STARFLEETOP 0x004358c2
tChannelGroupManagerPart g_00903b40;

// MATCH-ONLY: the value is set by an inline constructor, as a definition with an initializer
// that calls a function cannot be claimed.
class g_00903b3c_Answer
{
public:
	g_00903b3c_Answer() { value = ((tApplication *)&g_00903b40)->fn_00637810(); }
	bool value;
};

// HYPOTHESIS: what the part answers at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x004358e7
g_00903b3c_Answer g_00903b3c;

// HYPOTHESIS: the global tAudioPriorityManagerPart at 0x00901700; its name is not known.
// FUNCTION: STARFLEETOP 0x00435a6e
// FUNCTION: STARFLEETOP 0x00435a62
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
