// Unit:      unsorted/fn_00687000.cpp
// Functions: 0x00687010 to 0x00687240, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TACTIONUSER_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: this unit holds the out-of-line copy
#define TVISNOTIFIEE_OUT_OF_LINE_CONSTRUCTOR __declspec(dllexport)	// MATCH-ONLY: and tVisNotifiee's
#define TVISOBJECT_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: and tVisObject's
#define tButtonAsset_strings 1	// tTextButton's destructor makes no call for its c_00684c00
#include "unsorted/tActionUser.h"
#include "unsorted/tPushBtnBase.h"

#include "unsorted/tPushRect.h"
#include "unsorted/tVisSprite.h"
#include "unsorted/tTextButton.h"

// MATCH-ONLY: the destructors below expand these, which other units define out of line.
inline tControl::~tControl() { fn_00686060(); }
inline tButton::~tButton() {}
inline tPushBtnBase::~tPushBtnBase() {}

// The out-of-line copy of tVisNotifiee's constructor (it stores vftable 0x007a1eec).
// MATCH-ONLY: dllexport on the inline constructor makes VC6 emit it and still inline it below.
// FUNCTION: STARFLEETOP 0x00687010
inline tVisNotifiee::tVisNotifiee()
{
}

// It stores tActionUser's vftable (0x007a3ee0), with the base constructors inlined.
// FUNCTION: STARFLEETOP 0x00687060
tActionUser::tActionUser()
{
}

// It stores tVisObject's vftable (0x007a2340).
// FUNCTION: STARFLEETOP 0x006870b0
tVisObject::tVisObject()
{
	field_60 = 0;
}

// The compiler's deleting destructor of tVisSprite.
// FUNCTION: STARFLEETOP 0x006870d0 ??_GtVisSprite@@UAEPAXI@Z

// The implicit destructor of tVisSprite, which 0x006870d0 calls.
// FUNCTION: STARFLEETOP 0x006870f0 ??1tVisSprite@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_006870f0( tVisSprite *p )
{
	p->tVisSprite::~tVisSprite();
}

// tPushRect's destructor, with those of its bases expanded.
// FUNCTION: STARFLEETOP 0x00687140
// FUNCTION: STARFLEETOP 0x00687160
tPushRect::~tPushRect()
{
}

// FUNCTION: STARFLEETOP 0x00687220
// FUNCTION: STARFLEETOP 0x00687240
tTextButton::~tTextButton()
{
}

// MATCH-ONLY: exists only to make this unit emit tVisSprite's vftable, and with it the deleting
// destructor above; not a function of the original.
tVisSprite *fn_emit_006870d0()
{
	return new tVisSprite;
}

// MATCH-ONLY: the same for tPushRect's vftable: its destructor's own store is optimized away.
tPushRect *fn_emit_00687140()
{
	return new tPushRect;
}

// The adjustor thunks of the two deleting destructors, in the second bases' vftables.
// FUNCTION: STARFLEETOP 0x00687840 ??_EtPushRect@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x00687850 ??_EtTextButton@@WBBA@AEPAXI@Z
