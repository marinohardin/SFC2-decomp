// Unit:      unsorted/tAIFighterOfficer.cpp
// Functions: 0x00515a0d to 0x00515bab, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/fn_00450ae5_Object.h"
#include "unsorted/tObject_0096eca8.h"

extern tEntityMgr g_008e1060;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e2f0; its name is not known.
// FUNCTION: STARFLEETOP 0x005159ea
// FUNCTION: STARFLEETOP 0x005159fb
g_0096d858_Owner g_0096e2f0;

// FUNCTION: STARFLEETOP 0x00515a0d
tAIFighterOfficer::tAIFighterOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	*((bool *)this + 0x18) = false;
}

// MATCH-ONLY: the members at +0x14 and +0x18, read by offset. The object is 0x1c bytes, but
// declaring them lowers the partial score of tAICaptain's constructor (see the class).
// FUNCTION: STARFLEETOP 0x00515a29
void tAIFighterOfficer::vfunction2(int *param_1, int param_2)
{
	int i;
	if (!*((bool *)this + 0x18))
	{
		*((bool *)this + 0x18) = true;
		for (i = 0; i < 4; i++)
			((bool *)this + 0x14)[i] = false;
	}
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (!ship || !g_008e1060.fn_0042496f(param_2))
		return;
	if (!ship->field_0xad4->vfunction89())
		return;
	if (((tShuttleBaySystem *)ship->field_0xad4->vfunction89())->vfunction10() < 1)
		return;
	tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_0xad4->vfunction89();
	for (i = 0; i < 4; i++)
	{
		if (((fn_00450ae5_Object *)bay)->fn_00450ae5(i) < 1)
			((bool *)this + 0x14)[i] = false;
	}
	if (fField08 && param_2 != -1)
	{
		if (gObject_0096eca8.fn_00528fbc(fShipID, param_2) < 400.0f)
		{
			for (i = 0; i < 4; i++)
			{
				if (!((bool *)this + 0x14)[i] && bay->vfunction134(i) > 0 && !g_00967af4->vfunction4())
				{
					bay->field_4cc = 0;
					bay->vfunction120(i, 0);
					bay->fn_0044f98f(i);
				}
				else if (!((bool *)this + 0x14)[i] && bay->vfunction116(i) > 0)
				{
					bay->field_4cc = 3;
					bay->vfunction120(i, 3);
				}
				((bool *)this + 0x14)[i] = true;
			}
		}
	}
	else
	{
		for (i = 0; i < 4; i++)
		{
			if (((bool *)this + 0x14)[i])
			{
				((bool *)this + 0x14)[i] = false;
				bay->field_4cc = 4;
				bay->vfunction120(i, 4);
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00515bab
bool tAIFighterOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship)
	{
		char count = 0;
		tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_0xad4->vfunction89();
		if (bay)
		{
			for (int i = 0; i < 4; i++)
			{
				count += bay->vfunction134(i);
				count += bay->vfunction116(i);
			}
			if (count > 0)
				return true;
		}
	}
	return false;
}
