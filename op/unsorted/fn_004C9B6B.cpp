// Unit:      unsorted/fn_004C9B6B.cpp
// Functions: 0x004c9b6b to 0x004c9b6b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPushToggle.h"

// HYPOTHESIS: the class the symbol table names tNonSelectableBtn (RTTI, vftable 0x007a4724, and
// 0x007a4718 for the tVisNotifiee part at +0x110); it adds nothing to tPushToggle's 0x184 bytes
// and its constructor is inline in the factory.
class fn_004c9b6b_object : public tPushToggle
{
public:
	fn_004c9b6b_object() {}
	virtual ~fn_004c9b6b_object();
};

// HYPOTHESIS: the factory of that class, as 0x004c8f19 is tPushToggle's.
// FUNCTION: STARFLEETOP 0x004c9b6b
fn_004c9b6b_object *fn_004c9b6b()
{
	return new fn_004c9b6b_object;
}
