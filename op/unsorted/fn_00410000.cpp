// Unit:      unsorted/fn_00410000.cpp
// Functions: 0x004102d9 to 0x00410466, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: see the guard in unsorted/tEntity.h.
#define TENTITY_TRAIT_LIST 1

#include <string.h>
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tETrait.h"
#include "unsorted/tObject_0096ed60.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004102d9
void tPhysicalEntity::fn_004102d9(int aFlag, tID aID, int a3, int a4, int a5)
{
	if (aFlag & fScriptNotify)
	{
		if (!(aFlag & 0x20002))
			fScriptNotify &= ~aFlag;
		gObject_0096ed60.fn_0052c6cf(fTeam, fID, aFlag, aID, a3, a4, a5, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
}

// HYPOTHESIS: the list at +0x10 holds the entity's traits (tETrait, linked through +0x4 and
// +0x8). The new trait is asked about with mode 2 and then given the entity.
// FUNCTION: STARFLEETOP 0x00410339
bool tEntity::fn_00410339(tETrait *aTrait)
{
	if (!aTrait)
		return false;
	for (tETrait *node = (tETrait *)fField10; node; node = (tETrait *)node->field_4)
	{
		if (node == aTrait || !node->vfunction5(2, (tPoint3 *)aTrait, 0))
			return false;
	}
	aTrait->field_8 = 0;
	aTrait->field_4 = (int)fField10;
	if (fField10)
		((tETrait *)fField10)->field_8 = (int)aTrait;
	fField10 = (tObject_0040ffc9_node *)aTrait;
	aTrait->vfunction7((int)this);
	return true;
}

// FUNCTION: STARFLEETOP 0x004103e2
void tEntityShip::fn_004103e2(tObject_00413ac3_arg *aView)
{
	tETrait *next;
	for (tETrait *node = (tETrait *)fField10; node; node = next)
	{
		next = (tETrait *)node->field_4;
		if (node)
		{
			tEntityShip *owner;
			if (stricmp(node->vfunction6(), "tETrait_DoomsdayMouth") != 0
				|| !(owner = (tEntityShip *)g_008e1060.fn_004249c0(this))
				|| owner->field_870 != 0xf
				|| ((vfunction33_result *)owner)->fn_0041021f())
				node->vfunction3(aView);
		}
	}
}
