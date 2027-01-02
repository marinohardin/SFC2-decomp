// Unit:      unsorted/fn_004F66D9.cpp
// Functions: 0x004f66d9 to 0x004f66d9, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: fn_004f610f_class has no header yet; this reduced declaration only gives the factory below
// the size 0x1c0 and the constructor at 0x004f610f.
class fn_004f610f_class
{
public:
	fn_004f610f_class();

	char	pad00[0x1c0];
};

// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004f66d9
fn_004f610f_class *fn_004f66d9()
{
	static tObject_0040ce21 report("Sam Itches?");
	return new fn_004f610f_class;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f6738 _$E2
