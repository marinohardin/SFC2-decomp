//	tAIDefensiveOfficer.cpp: tAIDefensiveOfficer.
// Evidence:  class (RTTI; original file unknown)

#define tObject_00528a11_COPY_00514f8b 1
#include "unsorted/fn_00514f8b_owner.h"
#include "tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_00523967_member94.h"

extern tEntityMgr g_008e1060;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e218; its name is not known.
// FUNCTION: STARFLEETOP 0x00514e7e
// FUNCTION: STARFLEETOP 0x00514e8f
g_0096d858_Owner g_0096e218;

// FUNCTION: STARFLEETOP 0x00514ea1
tAIDefensiveOfficer::tAIDefensiveOfficer(int aShipID)
	: tAIShieldReinforcementOfficer(aShipID), field_0x24(0), field_0x28(-1), field_0x30(0.0)
{
	for (int i = 0; i < 4; i++)
		field_0x3c[0][i] = 0.0f;
}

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

// FUNCTION: STARFLEETOP 0x00514ef4
tAIDefensiveOfficer::~tAIDefensiveOfficer()
{
}

// FUNCTION: STARFLEETOP 0x00514f06
void tAIDefensiveOfficer::fn_00514f06(int *param_1, int param_2)
{
	if (!field_0x24)
	{
		field_0x24 = 1;
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		if (ship)
		{
			tObject_00523967_member94 *object = ship->field_0xad4->vfunction94();
			if (object)
				object->vfunction105();
		}
	}
	field_0x28 = param_2;
}

// FUNCTION: STARFLEETOP 0x00514f4b
// HYPOTHESIS: the header's vfunction15, whose arguments and use of the target ID at 0x28 agree
// with this body; the analysis names it by vtable slot 6. The second argument is unused.
// The selector is passed by value through its copy constructor (0x00514f8b; see the MATCH-ONLY
// forwarder in tObject_00528a11.h).
// MATCH-ONLY: the goto into the second test's block places the one shared zero return ahead of the
// table return, as the original does.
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
