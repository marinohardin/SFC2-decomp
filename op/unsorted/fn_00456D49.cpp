// Unit:      unsorted/fn_00456D49.cpp
// Functions: 0x00456d49 to 0x00456f83, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTransporterSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tSensorGroupSystem.h"

extern tEntityMgr g_008e1060;

// The specialization is defined in unsorted/fn_00457000.cpp.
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
