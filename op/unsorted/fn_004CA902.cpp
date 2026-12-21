// Unit:      unsorted/fn_004CA902.cpp
// Functions: 0x004ca902 to 0x004ca902, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tVisObject.h"

// HYPOTHESIS: stands in for tQuickTipRectangle (vftable 0x007a4fd8), which only
// unsorted/tQuickTipRectangle.cpp declares; the factory builds one with its constructor inline.
class fn_004ca902_object : public tVisObject
{
public:
	virtual ~fn_004ca902_object();
};

// FUNCTION: STARFLEETOP 0x004ca902
tVisObject *fn_004ca902()
{
	return new fn_004ca902_object;
}
