// Unit:      unsorted/fn_004C8EA3.cpp
// Functions: 0x004c8ea3 to 0x004c8eee, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBtn.h"

// HYPOTHESIS: a class that adds nothing to tValueBtn; its constructor is inline in the factory.
class fn_004c8ea3_object : public tValueBtn
{
public:
	fn_004c8ea3_object() {}
	virtual ~fn_004c8ea3_object();
};

// HYPOTHESIS: the factory of that class.
// FUNCTION: STARFLEETOP 0x004c8ea3
fn_004c8ea3_object *fn_004c8ea3()
{
	return new fn_004c8ea3_object;
}
