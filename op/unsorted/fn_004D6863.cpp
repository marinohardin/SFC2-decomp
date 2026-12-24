// Unit:      unsorted/fn_004D6863.cpp
// Functions: 0x004d6863 to 0x004d68ec, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tVarImageBtn.h"

// HYPOTHESIS: a class that adds nothing to tSystemButton; its constructor is inline in the factory.
class fn_004d68ec_object : public tSystemButton
{
public:
	fn_004d68ec_object() {}
	virtual ~fn_004d68ec_object();
};

// HYPOTHESIS: the factory of that class.
// FUNCTION: STARFLEETOP 0x004d68ec
fn_004d68ec_object *fn_004d68ec()
{
	return new fn_004d68ec_object;
}
