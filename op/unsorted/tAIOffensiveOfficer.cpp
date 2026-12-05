//	tAIOffensiveOfficer.cpp: tAIOffensiveOfficer, the AI officer that rates headings for attack.
// Evidence:  class (RTTI; original file unknown)

#include "tAIOffensiveOfficer.h"
#include "tState_Tactical.h"

// FUNCTION: STARFLEETOP 0x00518c26
// FUNCTION: STARFLEETOP 0x00518c42
tAIOffensiveOfficer::~tAIOffensiveOfficer()
{
	if (field_0xf4 != 0)
		delete field_0xf4;
	for (int i = 0; i < field_0xf8; i++)
		delete field_0xfc[i];
}

// FUNCTION: STARFLEETOP 0x00518f59
float tAIOffensiveOfficer::fn_00518f59(int *param_1, int param_2)
{
	if (field_0x9c == -1)
		return 0.0f;
	fn_00518f89();
	return field_0xd0[param_1[1]][param_1[2]];
}
