// Unit:      unsorted/tAIECMOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tPriorityPowerRequest.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0042496f_member96.h"

extern tEntityMgr g_008e1060;

int fn_0043ecde(float param_1);
int fn_0043ed12(int param_1);

// FUNCTION: STARFLEETOP 0x0051536e
bool tAIECMOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship && ship->field_0xad4->vfunction85())
		return true;
	return false;
}

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e2a8; its name is not known.
// FUNCTION: STARFLEETOP 0x00515653
// FUNCTION: STARFLEETOP 0x00515664
g_0096d858_Owner g_0096e2a8;

// FUNCTION: STARFLEETOP 0x00515676
tAIECMOfficer::tAIECMOfficer(int aShipID)
	: tAIOfficer(aShipID), field_0x24(0), field_0x25(0), field_0x4c(true)
{
	field_0x1c = 0.0f;
	field_0x20 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x005156d8
void tAIECMOfficer::vfunction2(int *param_1, int param_2)
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
	if (!fField08 || param_2 == -1 || fField0c < 0.3 || ((tEntityShip *)ship)->fn_00419c87() || !ship || !target)
		return;
	tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
	bool flag;
	if (cloak && cloak->vfunction102(&flag))
		return;
	field_0x24 = 0;
	if (fField0c < 0.6)
		return;
	tSensorGroupSystem *targetSensors = (tSensorGroupSystem *)target->field_0xad4->vfunction85();
	tSensorGroupSystem *sensors = (tSensorGroupSystem *)ship->field_0xad4->vfunction85();
	if (!targetSensors || !sensors)
		return;
	float limit;
	if (field_0x4c)
		limit = 6.0f;
	else
		limit = 6 - field_0x4e;
	// MATCH-ONLY: total also holds the first term here; a local of its own moves the stack slots
	// of value, total and the level.
	float total = targetSensors->fn_0043e78a(0);
	float value = total + targetSensors->fn_0043e768();
	int shift = 0;
	if (value < 0.0f)
		shift = fn_0043ecde(-value);
	shift++;
	field_0x25 = 0;
	total = 0.0f;
	for (int i = 0; i < 3; i++)
	{
		int level = shift + i;
		int points = fn_0043ed12(level) + value - total;
		if (points <= 0)
			points = 1;
		float cost = points;
		float sum = cost + total;
		if (sum > limit)
			break;
		total = sum;
		field_0x28[field_0x25].field_0x0 = sum;
		field_0x28[field_0x25].field_0x4 = cost;
		if (points != 0)
			field_0x28[field_0x25].field_0x8 = level * 15.0f / cost;
		else
		{
			field_0x28[field_0x25].field_0x8 = 1000.0f;
			field_0x24++;
		}
		field_0x25++;
	}
	unsigned char current = field_0x24;
	if (field_0x25 > current)
	{
		field_0x20 = field_0x28[current].field_0x4;
		field_0x1c = field_0x28[current].field_0x8;
	}
	else
	{
		field_0x20 = 0.0f;
		field_0x1c = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x005158f0
bool tAIECMOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	++field_0x24;
	if (field_0x24 < field_0x25)
	{
		field_0x20 = field_0x28[field_0x24].field_0x4;
		field_0x1c = field_0x28[field_0x24].field_0x8;
		return true;
	}
	field_0x20 = 0.0f;
	field_0x1c = 0.0f;
	return false;
}

// FUNCTION: STARFLEETOP 0x0051593b
void tAIECMOfficer::vfunction2()
{
	// HYPOTHESIS and MATCH-ONLY: the same shape as tAIECCMOfficer's (0x005155bf), for the ECM
	// value at the sensors' +0xd4.
	float power = reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	float level = 0.0f;
	double total = 0.0;
	for (int i = 0; i < field_0x25; i++)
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
			tMinMaxInt *ecm = &sensors->field_d4;
			ecm->vfunction2(level);
		}
	}
}

// FUNCTION: STARFLEETOP 0x005159ba
float tAIECMOfficer::vfunction6_for_tExtraEnergyRequest()
{
	return field_0x1c;
}

// FUNCTION: STARFLEETOP 0x00518603
float tAIECMOfficer::vfunction3_for_tExtraEnergyRequest()
{
	return field_0x20;
}
