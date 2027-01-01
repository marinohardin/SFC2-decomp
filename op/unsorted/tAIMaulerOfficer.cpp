// Unit:      unsorted/tAIMaulerOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIMaulerOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"

extern tEntityMgr g_008e1060;
extern float g_007962f8;	// 10.0f
extern float g_007af938;	// 6.0f
extern float g_007af93c;	// 11.0f
extern float g_007af940;	// 21.0f
extern float g_007af944;	// 2.0f
extern float g_007af948;	// 1.0f
extern float g_007af94c;	// 0.5f

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096d858; its name is not known.
// FUNCTION: STARFLEETOP 0x005129e0
// FUNCTION: STARFLEETOP 0x005129f1
g_0096d858_Owner g_0096d858;

// FUNCTION: STARFLEETOP 0x00512a03
tAIMaulerOfficer::tAIMaulerOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x20)
{
}

// FUNCTION: STARFLEETOP 0x00512a28
int tAIMaulerOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(field_0x30);
	if (!ship || ship->fn_00419c87())
		return 0;
	return tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
}

// FUNCTION: STARFLEETOP 0x00512a62
float tAIMaulerOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3)
{
	int value = (int)fn_00512b45();
	float factor = g_007af948;
	tEntity *ship = (tEntity *)g_008e1060.fn_0042496f(fShipID);
	tEntity *target = (tEntity *)g_008e1060.fn_0042496f(field_0x30);
	// HYPOTHESIS: bit 1 of the target's byte at +0x18 is a flag of the entity; its meaning is not known.
	if (!ship || !target || !(((int8u *)target)[0x18] & 2))
		return 0.0f;
	float distance = g_008e1060.mGetDistanceFromEntities(ship, target);
	float scale = g_007962f8;
	float nearRange = g_007af938 * scale;
	float midRange = g_007af93c * scale;
	float farRange = scale * g_007af940;
	if (distance <= nearRange)
		factor = g_007af944;
	else if (distance > nearRange && distance <= midRange)
		factor = g_007af948;
	else if (distance > midRange && distance < farRange)
		factor = g_007af94c;
	return factor * value;
}

// FUNCTION: STARFLEETOP 0x00512b2c
bool tAIMaulerOfficer::vfunction10_for_tAIOfficer(int *param_1)
{
	if (fn_00512b45() != 0.0f)
		return true;
	return false;
}
