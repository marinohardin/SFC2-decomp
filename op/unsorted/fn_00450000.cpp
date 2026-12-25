// Unit:      unsorted/fn_00450000.cpp
// Functions: 0x00450021 to 0x00450346, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tScrollText_Base.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: as in unsorted/tNetMsg_kCreateSeeker.cpp.
extern const char g_0079de88[];

// HYPOTHESIS: launches what field_4c8 selects: a shuttle (0), one of the loaded kinds (1 to 4) or a
// group of fighters (5 to 8). With nothing selected (-1) it only warns the player.
// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x00450021
bool tShuttleBaySystem::fn_00450021()
{
	tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
	bool result = false;
	switch (field_4c8)
	{
	case 0:
		result = fn_0045013d();
		break;
	case 1:
		result = fn_004503ae();
		break;
	case 2:
		result = fn_004507b2();
		break;
	case 3:
		result = fn_0045063f();
		break;
	case 4:
		result = fn_0045052a();
		break;
	case 5:
	case 6:
	case 7:
	case 8:
		// The original does not use the result.
		((tEntityShip*)field_2c->vfunction108())->vfunction12();
		if (field_4cc != 4 && fn_0045022a() && field_108[field_4c8 - 5] > 0 && ship->vfunction32() != true)
		{
			fn_0044f98f(field_4c8 - 5);
			result = true;
		}
		break;
	case -1:
		{
			tID id = ((tEntityShip*)field_2c->vfunction108())->fID;
			if (((tObject_00525081*)&g_008e1060)->fn_00525081() == id)
				g_0096908c->vfunction5("ShuttleWarning", 0, (long)g_0079de88, 0.25f);
		}
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0045013d
bool tShuttleBaySystem::fn_0045013d()
{
	tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
	bool result = false;
	if (field_4cc != 4 && field_a0 != 0)
	{
		tEntityShip* owner = (tEntityShip*)field_2c->vfunction108();
		if (field_a0 != 0 && fn_0045022a() && owner && ship->vfunction32() != true)
		{
			// The original does not use the result.
			owner->vfunction12();
			for (int i = 0; i < 32; i++)
			{
				if (field_148[i] != 0)
				{
					result = fn_0044f9fc(i);
					if (vfunction35())
						g_0084b47c->vfunction7(0x3e, -1);
					break;
				}
			}
			field_a0 = field_a0 - 1;
			field_3b8.vfunction3(0.0f);
		}
	}
	return result;
}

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
