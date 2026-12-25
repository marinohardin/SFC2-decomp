// Unit:      unsorted/fn_00455000.cpp
// Functions: 0x004555d4 to 0x004556aa, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/shipsys/tractor.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tMemoryPart.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004555d4
tObject_0045565f::tObject_0045565f(int aIndex) throw()
{
	field_0x0 = 0;
	field_0x4 = 0;
	field_0x8 = 0;
	field_0xc = aIndex;
	field_0x10.mSet(0.0f, 0.0f, 0.0f);
}

// FUNCTION: STARFLEETOP 0x004555fe
bool tObject_0045565f::fn_004555fe(int aID)
{
	for (int i = field_0x4; i > 0; i--)
	{
		if (field_0x0[i - 1] == aID)
			return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00455624
void tObject_00455897::fn_00455624(int aID)
{
	for (int i = 0; i < field_0x4; i++)
	{
		if (field_0x0[i] && field_0x0[i]->fn_004555fe(aID) == true)
			fn_004558e4(field_0x0[i]->field_0xc);
	}
}

// Empties the item: each of its entities leaves the clump, then the array is freed.
// FUNCTION: STARFLEETOP 0x0045565f
void tObject_0045565f::fn_0045565f()
{
	while (field_0x4 > 0)
	{
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(field_0x0[field_0x4 - 1]);
		if (entity)
			entity->field_0x194 = -1;
		field_0x4--;
	}
	if (field_0x0)
	{
		tMemoryPart::Search_tMemoryPart()->vfunction10(field_0x0);
		field_0x0 = 0;
		field_0x4 = 0;
		field_0x8 = 0;
	}
}

// The clump's movement: the average of its ships' movements, weighted by slot 54's value.
// HYPOTHESIS: a clump that holds a ship of kind 7 or 8 (field_a40) does not move.
// FUNCTION: STARFLEETOP 0x004556aa
void tObject_0045565f::fn_004556aa(float aElapsed)
{
	bool fixed = false;
	int i = field_0x4;
	field_0x10.mSet(0.0f, 0.0f, 0.0f);
	float total = 0.0f;
	if (i > 0)
	{
		for (; i > 0; i--)
		{
			tPoint3 point(0.0f, 0.0f, 0.0f);
			tID id = field_0x0[i - 1];
			tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(id);
			tEntityShip *ship = (tEntityShip *)g_008e1060.fn_004249c0(entity);
			if (ship)
			{
				if (ship->field_a40 == 7 || ship->field_a40 == 8)
					fixed = true;
				ship->vfunction73(&point, aElapsed);
				float weight = ship->vfunction55();
				field_0x10 = field_0x10 + point * weight;
				total += weight;
			}
			else if (entity)
				total += entity->vfunction55();
		}
		if (total != 0.0 && !fixed)
			field_0x10 = field_0x10 * (1.0f / total);
		else
			field_0x10.mSet(0.0f, 0.0f, 0.0f);
	}
}
