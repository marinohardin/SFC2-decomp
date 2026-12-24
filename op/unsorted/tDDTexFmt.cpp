// Unit:      unsorted/tDDTexFmt.cpp
// Functions: 0x006a6e90 to 0x006a6e90, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tGLPixFmt.h"

// HYPOTHESIS: a tGLPixFmt with no member of its own to destroy. The SDK library's symbols name
// both functions (??_GtDDTexFmt@@UAEPAXI@Z at 0x006a6e90, ??1tDDTexFmt@@UAE@XZ at 0x006a8730);
// tDDPixFmt's have the same bodies.
class tDDTexFmt : public tGLPixFmt
{
public:
	tDDTexFmt() : tGLPixFmt( (ePixFmtID)0 ) {}
	virtual ~tDDTexFmt();
};

// FUNCTION: STARFLEETOP 0x006a6e90
// FUNCTION: STARFLEETOP 0x006a8730
tDDTexFmt::~tDDTexFmt()
{
}

// MATCH-ONLY: exists only to make this unit emit the vftable, and with it the deleting destructor
// above; not a function of the original.
tDDTexFmt *fn_emit_006a6e90()
{
	return new tDDTexFmt;
}
