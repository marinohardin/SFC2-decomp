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
	int difference = aCount - fn_00456a73(aID);
	if (difference > 0)
		fn_00456d81(aID, difference);
	else if (difference < 0)
		fn_00456e0d(aID, -difference);
}

// FUNCTION: STARFLEETOP 0x00456e0d
bool tTransporterSystem::fn_00456e0d(int id, int count)
{
	bool found = false;
	std::vector<tTransporterHoldItem>::iterator it = m_c4.begin();
	while (it != m_c4.end())
	{
		if (it->m_0c == id)
		{
			it->m_10 -= count;
			if (it->m_10 <= 0)
				it = m_c4.erase(it);
			found = true;
		}
		it++;
		if (found)
			break;
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x00456e51
bool tTransporterSystem::fn_00456e51(tEntityShip *source, tEntityShip *target)
{
	if (!source->vfunction32() && !target->vfunction32() &&
		g_008e1060.mGetDistanceFromEntities(source, target) <= 59.999f)
		return true;
	return false;
}

// Says whether the transporters can send to the target now: ready, in reach, and the target
// seen by the ship's sensors.
// FUNCTION: STARFLEETOP 0x00456e93
bool tTransporterSystem::fn_00456e93()
{
	int sourceID = vfunction37();
	int targetID = vfunction38();
	if (!fn_00455de9())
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
	int state = fn_00456f6d(target, source);
	if ((state == 0 || state == 1) && fn_00456e51(target, source) && seen)
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x00456f6d
int tTransporterSystem::fn_00456f6d( tEntityShip *source, tEntityShip *target )
{
	tShieldSystem *shield;
	return fn_00456f83( source, target, &shield );
}

// Says whether the shields between the two ships let a transporter through: -1 when the source's
// shield facing the target is up, 1 when only the target's is, 0 when neither is. Stores the
// target's shield facing the source.
// FUNCTION: STARFLEETOP 0x00456f83
int tTransporterSystem::fn_00456f83( tEntityShip *source, tEntityShip *target, tShieldSystem **shield )
{
	int result = 0;
	*shield = 0;

	int bits = fn_00454339(g_008e1060.fn_004245e1(source, target));
	int facing = 0;
	for (; bits; bits >>= 1)
		facing++;
	facing--;
	if (source->fn_004156b8(facing) > 0)
		result = -1;

	bits = fn_00454339(g_008e1060.fn_004245e1(target, source));
	facing = 0;
	for (; bits; bits >>= 1)
		facing++;
	facing--;

	tShieldGroup *shields = (tShieldGroup *)target->field_ad4->vfunction93();
	if (!shields)
		return 0;
	*shield = shields->fn_00441226(facing);
	if (target->fn_004156b8(facing) && result == 0)
		return 1;
	return result;
}
