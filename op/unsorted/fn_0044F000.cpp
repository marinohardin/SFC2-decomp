// Unit:      unsorted/fn_0044F000.cpp
// Functions: 0x0044f17d to 0x0044f88f, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: param_1 is a truth value, since only its low byte is read (cmp byte ptr, 1); it is an
// int here as the callers declare it. When it is 1 the distance and state tests are skipped.
// FUNCTION: STARFLEETOP 0x0044f17d
void tShuttleBaySystem::fn_0044f17d(int param_1)
{
	vfunction33_result* owner = field_2c->vfunction108();
	for (int i = 0; i < 4; i++)
	{
		if (field_318[i] != -1)
		{
			if ((char)param_1 == 1 || g_008e1060.mGetDistanceFromEntities(field_318[i], owner->field_1c) < 0.5f)
			{
				tPhysicalEntity* entity = (tPhysicalEntity*)g_008e1060.fn_004249d3(field_318[i]);
				if ((char)param_1 == 1 || (field_2c && !field_2c->vfunction44() && entity && !entity->field_0x110))
				{
					fn_0044f39b(i, field_318[i]);
					field_318[i] = -1;
				}
			}
		}
	}
}

// HYPOTHESIS: param_1 as in fn_0044f17d.
// FUNCTION: STARFLEETOP 0x0044f222
void tShuttleBaySystem::fn_0044f222(int param_1)
{
	vfunction33_result* owner = field_2c->vfunction108();
	for (int i = 0; i < 32; i++)
	{
		if (field_328[i] != -1)
		{
			if ((char)param_1 == 1 || g_008e1060.mGetDistanceFromEntities(field_328[i], owner->field_1c) < 0.5f)
			{
				tPhysicalEntity* entity = (tPhysicalEntity*)g_008e1060.fn_004249d3(field_328[i]);
				if ((char)param_1 == 1 || (field_2c && !field_2c->vfunction44() && entity && !entity->field_0x110))
				{
					fn_0044f2c7(i, field_328[i]);
					field_328[i] = -1;
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0044f2c7
void tShuttleBaySystem::fn_0044f2c7(int param_1, int param_2)
{
	tEntityShip* ship = (tEntityShip*)g_008e1060.fn_0042496f(param_2);
	if (ship)
	{
		field_a0 = field_a0 + 1;
		field_248[param_1] = 0;
		field_1c8[param_1] = -1;
		field_148[param_1] = 1;
		ship->vfunction69(true);
		if (vfunction35())
			g_0084b47c->vfunction7(0x46, -1);
		field_3b8.vfunction3(0.0f);
		field_3dc.vfunction3(0.0f);
		field_400.vfunction3(0.0f);
		field_424.vfunction3(0.0f);
	}
}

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
