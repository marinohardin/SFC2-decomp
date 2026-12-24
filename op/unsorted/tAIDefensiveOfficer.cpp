//	tAIDefensiveOfficer.cpp: tAIDefensiveOfficer.
// Evidence:  class (RTTI; original file unknown)

#include "tAICaptain.h"

// FUNCTION: STARFLEETOP 0x00514ed8
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tAIDefensiveOfficer* tAIDefensiveOfficer::scalar_deleting_destructor( unsigned char flags )
{
	this->tAIDefensiveOfficer::~tAIDefensiveOfficer();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00514f4b
// HYPOTHESIS: the header's vfunction15, whose arguments and use of the target ID at 0x28 agree
// with this body; the analysis names it by vtable slot 6. The second argument is unused.
// The original passes the selector through its copy constructor (0x00514f8b), which the
// selector's class does not declare yet.
// MATCH-ONLY: the goto into the second test's block places the one shared zero return ahead of the
// table return, as the original does; the plainer forms tried put it after.
float tAIDefensiveOfficer::vfunction15(int *param_1, int param_2)
{
	tObject_00528a11 *selector;
	if (field_0x28 == -1)
		goto none;
	{
		selector = (tObject_00528a11 *)param_1;
		fn_0051503d(*selector);
		if (field_0x38)
		{
none:
			return 0.0f;
		}
		return field_0x3c[selector->field_0x4][selector->field_0x8];
	}
}
