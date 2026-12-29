// Unit:      unsorted/fn_0044F000.cpp
// Functions: 0x0044f17d to 0x0044f88f, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the message's inline destructor, which 0x0044f559 has expanded.
#define CREATE_SHIP_INLINE_DTOR
#include <stdio.h>
#include <string.h>
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00439afa_Object.h"
#include "unsorted/fn_00571a58_owner.h"

// Defined in unsorted/fn_0045092A.cpp, fn_00520000.cpp and fn_0046A000.cpp; declared here so that
// they stay calls.
namespace std
{
template<> string __cdecl operator+(const string& _L, const char* _R);
}
template<> std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );
template<> std::list<int>::iterator std::list<int>::insert( iterator _P, const int& _X );

extern tEntityMgr g_008e1060;
extern fn_0040a621_List g_008949a0;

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

// HYPOTHESIS: queues the refit of a ship that has docked: how long its repair and its reload take,
// and how many it gets back from the bay's spares (field_4fc).
// FUNCTION: STARFLEETOP 0x0044f412
void tShuttleBaySystem::fn_0044f412(class tEntityShip* ship)
{
	fn_00439afa_Object* item = new fn_00439afa_Object((fn_004e2b02_ship_type*)ship);
	if (ship->field_874 == 1)
	{
		float health = ship->vfunction24();
		item->field_00 = ship->field_ad4->vfunction86()->vfunction10() * (1.0f / health - 1.0f) + 1.0f;
		if (item->field_00 > 10.0f)
			item->field_00 = 10.0f;
		item->field_08 = 0.5f;
		item->field_14 = 1;
	}
	else
	{
		int count = ship->field_ad4->vfunction86()->vfunction9();
		item->field_08 = count * 0.5f;
		int needed = item->field_10 - count;
		if (needed > field_4fc)
		{
			needed = field_4fc;
			field_4fc = 0;
		}
		else
			field_4fc -= needed;
		item->field_14 = needed + count;
		float time = (float)ship->field_ad4->field_820 / ship->field_ad4->field_82c;
		float extra = needed;
		item->field_00 = time + extra;
	}
	// MATCH-ONLY: push_back is reached through the folded copy claimed at 0x00571a69.
	((fn_00571a58_owner*)&field_8c)->fn_00571a69((int)&item);
}

// Launches a ship from the bay: one of the fighters in slot param_1 when param_3 is not 0, or the
// race's shuttle when it is.
// HYPOTHESIS: the original leaves the letter unset for a race above 16, as here.
// FUNCTION: STARFLEETOP 0x0044f559
void tShuttleBaySystem::fn_0044f559(int param_1, int param_2, int param_3)
{
	tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
	if (ship)
	{
		tShipSpecs specs;
		char letter;
		bool numbered = true;
		switch (ship->field_86c)
		{
			case 0: letter = 'F'; break;
			case 1: letter = 'K'; break;
			case 2: letter = 'R'; numbered = false; break;
			case 3: letter = 'L'; numbered = false; break;
			case 4: letter = 'H'; break;
			case 5: letter = 'G'; numbered = false; break;
			case 6: letter = 'I'; break;
			case 7: letter = 'Z'; break;
			case 16: letter = 'O'; break;
			case 8: letter = 'X'; break;
			case 9: letter = 'Y'; break;
			case 10: letter = 'P'; break;
			case 11: letter = 'T'; numbered = false; break;
			case 12: letter = 'B'; break;
			case 13: letter = 'S'; break;
			case 14: letter = 'W'; break;
			case 15: letter = 'C'; break;
		}
		char type[33];
		if (param_3 != 0)
		{
			if (param_3 > 0 && param_3 <= 4)
			{
				std::string name = vfunction112(param_1);
				// MATCH-ONLY: the copy is written twice; the compiler merges the two, and only then
				// does it keep the flag in bl as the original does.
				if (numbered)
				{
					sprintf(type, ":%d", param_2);
					name = name + type;
					strncpy(type, name.c_str(), 0x20);
				}
				else
					strncpy(type, name.c_str(), 0x20);
			}
			// MATCH-ONLY: the look-up is written in both branches and leaves by a goto; the compiler
			// merges the two, and only then does it keep `this' on the stack and param_1 in edi, and
			// save ebx and edi after the test of the ship, as the original does.
			if (!g_008949a0.dc_FindShipSpecs(type, &specs))
				goto done;
		}
		else
		{
			sprintf(type, "%c-SH", letter);
			if (!g_008949a0.dc_FindShipSpecs(type, &specs))
				goto done;
		}
		{
			tNetMsg_kCreateShipFromSpec msg;
			msg.field_0x4 = tPoint3(ship->fCurrPos);
			msg.field_0x1c = 0;
			tString title;
			if (param_3 != 0)
			{
				field_3a8[param_1] = msg.field_0x20 = g_008e1060.mGetNextPlayerID();
				title = "Fighter";
			}
			else
			{
				field_1c8[param_1] = msg.field_0x20 = g_008e1060.mGetNextPlayerID();
				title = "Shuttle";
			}
			msg.field_0x40 = 1;
			msg.field_0x44 = ship->fTeam;
			title.mEndStrAt(0x1f);
			strncpy(msg.field_0x74, title.mCharStr(0), 0x20);
			if (msg.field_0x44 < 0x14 && msg.field_0x44 >= 0)
			{
				specs.fn_00408ff5(&msg.field_0x24, 2);
				field_80.push_back(msg.field_0x20);
				gNetControl.mQueueMsg(&msg, 0xd, -1, 0.0);
			}
		}
		done: ;
	}
}

// FUNCTION: STARFLEETOP 0x0044f88f
tNetMsg_kCreateShipFromSpec::tNetMsg_kCreateShipFromSpec()
	: field_0x24((unsigned char *)field_0x74 + 0x20, 0x1e0), field_0x40(0), field_0x41(0),
	  field_0x44(0), field_0x48(0), field_0x274(-2), field_0x27c(0)
{
}
