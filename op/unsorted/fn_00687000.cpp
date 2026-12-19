// Unit:      unsorted/fn_00687000.cpp
// Functions: 0x00687010 to 0x00687240, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TACTIONUSER_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: this unit holds the out-of-line copy
#include "unsorted/tActionUser.h"
#include "unsorted/tPushBtnBase.h"

// HYPOTHESIS: tPushRect (RTTI) adds nothing its destructor has to release. Its own unit,
// unsorted/tPushRect.cpp, has no declaration of it yet.
class tPushRect : public tPushBtnBase
{
public:
	virtual ~tPushRect();
};

// It stores tActionUser's vftable (0x007a3ee0), with the base constructors inlined.
// FUNCTION: STARFLEETOP 0x00687060
tActionUser::tActionUser()
{
}

// MATCH-ONLY: tPushRect's destructor has no address of its own: the deleting destructor calls
// the tPushBtnBase destructor directly, as for an implicit or empty one, and this definition
// only makes the compiler emit it.
// FUNCTION: STARFLEETOP 0x00687140
tPushRect::~tPushRect()
{
}
