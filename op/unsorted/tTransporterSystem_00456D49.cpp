// Unit:      unsorted/tTransporterSystem_00456D49.cpp
// Functions: 0x00456d49 to 0x00456f83, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTransporterSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShieldSystem.h"

extern tEntityMgr g_008e1060;

int fn_00454339(short);

// The specialization is defined in unsorted/tTransporterSystem_00457026.cpp.
template<>
std::vector< tTransporterHoldItem >::iterator std::vector< tTransporterHoldItem >::erase( iterator _P );

// Brings the units of one kind held to the given count.
// FUNCTION: STARFLEETOP 0x00456d49
void tTransporterSystem::fn_00456d49(int aID, int aCount)
{
	int difference = aCount - dc_HasHoldItem(aID);
	if (difference > 0)
		dc_AddHoldItems(aID, difference);
	else if (difference < 0)
		dc_RemoveHoldItems(aID, -difference);
}

// FUNCTION: STARFLEETOP 0x00456e0d
bool tTransporterSystem::dc_RemoveHoldItems(int id, int count)
{
	bool found = false;
	std::vector<tTransporterHoldItem>::iterator item = m_c4.begin();
	while (item != m_c4.end())
	{
		if (item->m_0c == id)
		{
			item->m_10 -= count;
			if (item->m_10 <= 0)
				item = m_c4.erase(item);
			found = true;
		}
		item++;
		if (found)
			break;
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x00456e51
bool tTransporterSystem::dc_AreUncloakedAndInTransportRange(tEntityShip *ship1, tEntityShip *ship2)	// neither is cloaked (vfunction32), and they are in reach
{
	if (!ship1->vfunction32() && !ship2->vfunction32() &&
		g_008e1060.mGetDistanceFromEntities(ship1, ship2) <= 59.999f)
		return true;
	return false;
}

// Says whether the transporters can send to the target now: ready, in reach, and the target
// seen by the ship's sensors.
// FUNCTION: STARFLEETOP 0x00456e93
bool tTransporterSystem::dc_CanTransportToTarget()
{
	int sourceID = vfunction37();
	int targetID = vfunction38();
	if (!dc_HasReadyTransporter())
		return false;
	char seen = 0;
	tEntityShip *source = (tEntityShip *)g_008e1060.fn_0042496f(sourceID);
	if (source && source->vfunction32())
		return false;
	tSensorGroupSystem *sensors = source->field_ad4->vfunction84();
	tEntityShip *target;
	if (field_80 >= 0)
	{
		target = (tEntityShip *)g_008e1060.fn_0042496f(field_80);
		if (sensors)
			seen = sensors->fn_0043eb5f(field_80);
	}
	else
	{
		target = (tEntityShip *)g_008e1060.fn_0042496f(targetID);
		if (sensors)
			seen = sensors->fn_0043eb5f(targetID);
	}
	int state = dc_CheckShieldsBetween(target, source);
	if ((state == 0 || state == 1) && dc_AreUncloakedAndInTransportRange(target, source) && seen)
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x00456f6d
int tTransporterSystem::dc_CheckShieldsBetween( tEntityShip *ship1, tEntityShip *ship2 )
{
	tShieldSystem *shield;
	return dc_CheckShieldsAndFindSecondShipShield( ship1, ship2, &shield );
}

// Says whether the shields between the two ships let a transporter through: -1 when the first ship's
// shield facing the second is up, 1 when only the second's is, 0 when neither is. Stores the
// second's shield facing the first ship.
// FUNCTION: STARFLEETOP 0x00456f83
int tTransporterSystem::dc_CheckShieldsAndFindSecondShipShield( tEntityShip *ship1, tEntityShip *ship2, tShieldSystem **shield )	// -1 when the ship1's shield is up, 1 when only the ship2's is, 0 when neither
{
	int state = 0;
	*shield = 0;

	int facingBits = fn_00454339(g_008e1060.fn_004245e1(ship1, ship2));
	int facing = 0;
	for (; facingBits; facingBits >>= 1)
		facing++;
	facing--;
	if (ship1->fn_004156b8(facing) > 0)
		state = -1;

	facingBits = fn_00454339(g_008e1060.fn_004245e1(ship2, ship1));
	facing = 0;
	for (; facingBits; facingBits >>= 1)
		facing++;
	facing--;

	tShieldGroup *shields = (tShieldGroup *)ship2->field_ad4->vfunction93();
	if (!shields)
		return 0;
	*shield = shields->fn_00441226(facing);
	if (ship2->fn_004156b8(facing) && state == 0)
		return 1;
	return state;
}
