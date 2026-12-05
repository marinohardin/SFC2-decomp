//	tAIDefensiveOfficer.cpp: tAIDefensiveOfficer.
// Evidence:  class (RTTI; original file unknown)

#include "tAICaptain.h"

// FUNCTION: STARFLEETOP 0x00514f4b
// HYPOTHESIS: the header's vfunction15, whose arguments and use of the target ID at 0x28 agree
// with this body; the analysis names it by vtable slot 6. The second argument is unused.
// The original passes the selector through its copy constructor (0x00514f8b), which the
// selector's class does not declare yet.
float tAIDefensiveOfficer::vfunction15(int *param_1, int param_2)
{
	if (field_0x28 != -1)
	{
		tObject_00528a11 *selector = (tObject_00528a11 *)param_1;
		fn_0051503d(*selector);
		return field_0x38 ? 0.0f : field_0x3c[selector->field_0x4][selector->field_0x8];
	}
	return 0.0f;
}
