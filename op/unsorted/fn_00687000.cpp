// Unit:      unsorted/fn_00687000.cpp
// Functions: 0x00687010 to 0x00687240, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TACTIONUSER_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: this unit holds the out-of-line copy
#define TVISNOTIFIEE_OUT_OF_LINE_CONSTRUCTOR __declspec(dllexport)	// MATCH-ONLY: and tVisNotifiee's
#define TVISOBJECT_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: and tVisObject's
#include "unsorted/tActionUser.h"
#include "unsorted/tPushBtnBase.h"

// HYPOTHESIS: tPushRect (RTTI) adds nothing its destructor has to release. Its own unit,
// unsorted/tPushRect.cpp, has no declaration of it yet.
class tPushRect : public tPushBtnBase
{
public:
	virtual ~tPushRect();
};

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

// MATCH-ONLY: tPushRect's destructor has no address of its own: the deleting destructor calls
// the tPushBtnBase destructor directly, as for an implicit or empty one, and this definition
// only makes the compiler emit it.
// FUNCTION: STARFLEETOP 0x00687140
tPushRect::~tPushRect()
{
}
