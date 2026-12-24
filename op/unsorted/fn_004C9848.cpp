// Unit:      unsorted/fn_004C9848.cpp
// Functions: 0x004c9848 to 0x004c987b, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tVarImageBtn.h"

// HYPOTHESIS: a class that adds nothing to tVarImageBtn; its constructor is inline in the factory.
class fn_004c987b_object : public tVarImageBtn
{
public:
	fn_004c987b_object() {}
	virtual ~fn_004c987b_object();
};

// HYPOTHESIS: the factory of that class.
// FUNCTION: STARFLEETOP 0x004c987b
fn_004c987b_object *fn_004c987b()
{
	return new fn_004c987b_object;
}
