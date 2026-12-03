// Unit:      unsorted/fn_0046B650.cpp
// Functions: 0x0046b650 to 0x0046bf4d, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the symbol table gives no class for 0x0046b6ac or its callee 0x0046b731; only
// the vector member at 0x1c, destroyed after the call, is recovered.
class fn_0046b6ac_Object {
public:
	~fn_0046b6ac_Object();
	void fn_0046b731();
	char m00[0x1c];
	fn_005717f7_vector m1c;
};

// FUNCTION: STARFLEETOP 0x0046b6ac
fn_0046b6ac_Object::~fn_0046b6ac_Object()
{
	fn_0046b731();
}
