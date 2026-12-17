// Unit:      unsorted/tAIECCMOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tPriorityPowerRequest.h"
#include "unsorted/tSensorGroupSystem.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00515599
float tAIECCMOfficer::vfunction3_for_tExtraEnergyRequest()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	// HYPOTHESIS: 0x13 is a kind of ship that asks for no power here.
	if (ship->field_0x870 == 0x13)
		return 0.0f;
	// HYPOTHESIS: a float in the officer's own data, at its 0x20.
	// MATCH-ONLY: read by offset from the amount, for the reason given in vfunction2.
	return (&field_0x4)[2];
}

// FUNCTION: STARFLEETOP 0x005155bf
void tAIECCMOfficer::vfunction2()
{
	// HYPOTHESIS: 0x00524109 reads and clears only tEnergyRequest's amount, so this request calls
	// it too, though the symbol table puts it on tPriorityPowerRequest.
	// MATCH-ONLY: the request is found from its amount (4 bytes in, past the vftable pointer),
	// because a cast of this to tPriorityPowerRequest tests for null.
	float power = reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	float level = 0.0f;
	// HYPOTHESIS: a double; a float total adds a copy on the FPU stack.
	double total = 0.0;
	// HYPOTHESIS: the officer's own data, from its 0x25 (the number of settings) and 0x28
	// (12-byte settings: a value, then the power it adds to the total needed).
	// MATCH-ONLY: read by offset from the amount (the officer's 0x18) and not declared in the
	// class: the officer is 0x50 bytes, but giving it that size in tAICaptain.h moves the code of
	// the partial tAICaptain constructor and lowers its score.
	for (int i = 0; i < reinterpret_cast<const unsigned char *>(&field_0x4)[0xd]; i++)
	{
		const float *cost = &field_0x4 + 5 + i * 3;
		total += *cost;
		if (power < total)
			break;
		level = reinterpret_cast<const int *>(cost)[-1];
	}
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship)
	{
		tSensorGroupSystem *sensors = (tSensorGroupSystem *)ship->field_0xad4->vfunction85();
		if (sensors)
		{
			tMinMaxFloat *eccm = &sensors->field_f8;
			eccm->vfunction2(level);
		}
	}
}
