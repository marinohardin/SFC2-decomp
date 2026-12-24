// Unit:      unsorted/fn_00456D49.cpp
// Functions: 0x00456d49 to 0x00456f83, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTransporterSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"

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
