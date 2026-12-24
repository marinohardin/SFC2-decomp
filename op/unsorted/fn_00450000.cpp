// Unit:      unsorted/fn_00450000.cpp
// Functions: 0x00450021 to 0x00450346, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0090be60.h"

extern tEntityMgr g_008e1060;

// MATCH-ONLY: the two inline tests give the original's loading of both teams into registers before
// each call to 0x00427581.
inline bool fn_00450346_differs(int a, int b)
{
	return a != b && gObject_0090be60->fn_00427581(a, b) != 2;
}

inline bool fn_00450346_not3(int a, int b)
{
	return gObject_0090be60->fn_00427581(a, b) != 3;
}

// FUNCTION: STARFLEETOP 0x00450346
bool tShuttleBaySystem::fn_00450346()
{
	tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
	if (ship)
	{
		tEntity* target = (tEntity*)g_008e1060.fn_0042496f(ship->vfunction12());
		if (target && fn_00450346_differs(ship->fTeam, target->fTeam)
			&& fn_00450346_not3(ship->fTeam, target->fTeam))
			return true;
	}
	return false;
}
