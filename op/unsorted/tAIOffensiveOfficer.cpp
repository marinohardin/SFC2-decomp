//	tAIOffensiveOfficer.cpp: tAIOffensiveOfficer, the AI officer that rates headings for attack.
// Evidence:  class (RTTI; original file unknown)

#include "tAIOffensiveOfficer.h"
#include "tState_Tactical.h"
#include "tAIWeaponOfficer.h"

// FUNCTION: STARFLEETOP 0x00518c26
// FUNCTION: STARFLEETOP 0x00518c42
tAIOffensiveOfficer::~tAIOffensiveOfficer()
{
	if (field_0xf4 != 0)
		delete field_0xf4;
	for (int i = 0; i < field_0xf8; i++)
		delete field_0xfc[i];
}

// FUNCTION: STARFLEETOP 0x00518cbc
bool tAIOffensiveOfficer::fn_00518cbc(tAIOfficer *aOfficer)
{
	if (((tAIWeaponOfficer *)aOfficer)->fn_00513fd4() > 0)
	{
		field_0xfc[field_0xf8++] = aOfficer;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00518f59
float tAIOffensiveOfficer::fn_00518f59(int *param_1, int param_2)
{
	if (field_0x9c == -1)
		return 0.0f;
	fn_00518f89();
	return field_0xd0[param_1[1]][param_1[2]];
}

// FUNCTION: STARFLEETOP 0x00519854
void tAIOffensiveOfficer::vfunction5(tObject_00525081 *param_1)
{
	field_0x17c = param_1;
	for (int i = 0; i < field_0xf8; i++)
		field_0xfc[i]->vfunction5(field_0x17c);
}
