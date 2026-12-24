// Unit:      unsorted/fn_0044F000.cpp
// Functions: 0x0044f17d to 0x0044f88f, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0044f39b
void tShuttleBaySystem::fn_0044f39b(int param_1, int param_2)
{
	tEntityShip* ship = (tEntityShip*)g_008e1060.fn_0042496f(param_2);
	if (ship)
	{
		ship->field_ad4->vfunction86()->vfunction9();
		fn_0044f412(ship);
		field_138[param_1] = 0;
		field_3a8[param_1] = -1;
		ship->vfunction69(true);
		if (vfunction35())
			g_0084b47c->vfunction7(0x46, -1);
	}
}

// FUNCTION: STARFLEETOP 0x0044f88f
tNetMsg_kCreateShipFromSpec::tNetMsg_kCreateShipFromSpec()
	: field_0x24((unsigned char *)field_0x74 + 0x20, 0x1e0), field_0x40(0), field_0x41(0),
	  field_0x44(0), field_0x48(0), field_0x274(-2), field_0x27c(0)
{
}
