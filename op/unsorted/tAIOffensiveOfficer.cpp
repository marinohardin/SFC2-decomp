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
