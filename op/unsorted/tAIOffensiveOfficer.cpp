//	tAIOffensiveOfficer.cpp: tAIOffensiveOfficer, the AI officer that rates headings for attack.
// Evidence:  class (RTTI; original file unknown)

#include "tAIOffensiveOfficer.h"
#include "tState_Tactical.h"
#include "tAIWeaponOfficer.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tAIAdmiral.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_0051a009_list.h"
#include "unsorted/fn_00514f8b_owner.h"
#include "unsorted/fn_005248f5_Range.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tObject_0051c81f_result.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tPhaserBank.h"
#include "unsorted/tShipSystems.h"

extern tEntityMgr g_008e1060;
extern double g_00c7c148;	// the current time
extern char g_0085922a;

// HYPOTHESIS: the officers at 0xfc seen through slot 11 (offset 0x28), which returns a float as
// tAIWeaponOfficer's 0x005142b3 does; tAIOfficer.h declares the slot void.
class c_00518f89_Officer
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual float vfunction11(tObject_00528a11 *param_1, int param_2, fn_0051a009_list *param_3, bool param_4);
};

// FUNCTION: STARFLEETOP 0x00518c26
// FUNCTION: STARFLEETOP 0x00518c42
tAIOffensiveOfficer::~tAIOffensiveOfficer()
{
	if (field_0xf4 != 0)
		delete field_0xf4;
	for (int i = 0; i < field_0xf8; i++)
		delete field_0xfc[i];
}

// FUNCTION: STARFLEETOP 0x00518cbc
bool tAIOffensiveOfficer::fn_00518cbc(tAIOfficer *aOfficer)
{
	if (((tAIWeaponOfficer *)aOfficer)->fn_00513fd4() > 0)
	{
		field_0xfc[field_0xf8++] = aOfficer;
		return true;
	}
	return false;
}

// Takes a selector and a target and hands them to every officer in the list, then does the same
// with the target the admiral finds in each of the ranges of angles around the first.
// FUNCTION: STARFLEETOP 0x00518cf0
void tAIOffensiveOfficer::vfunction2(int *param_1, int param_2)
{
	if (param_2 != -1 && g_008e1060.fn_0042496f(param_2) && field_0xa8)
	{
		if (!field_0xe8)
		{
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
			ship->field_0xad4->vfunction8();
			field_0xe8 = 1;
		}
		field_0x9c = param_2;
		((fn_00514f8b_owner *)&field_0xac)->fn_00514f8b((const fn_00514f8b_owner *)param_1);
		field_0xac.field_0x10 = field_0x9c;
		for (int i = 0; i < field_0xf8; i++)
			field_0xfc[i]->vfunction2((int *)&field_0xac, param_2);
		if (g_0085922a && g_008e1060.fn_0042496f(fShipID))
			fn_005191f9();

		if (field_0x178 != 0 && g_0090be9c->fn_004105b4() < fField0c)
		{
			int target = field_0x9c;
			short angle = gObject_0096eca8.fn_00528ed7(fShipID, target);
			short step = 0x2000 / (field_0x178 + 1);
			short low = angle + step / 2;
			short high = low + step;
			int j;
			for (j = 0; j < field_0x178; j++)
			{
				low &= 0x1fff;
				high &= 0x1fff;
				field_0x182[j].field_0x0 = low;
				field_0x182[j].field_0x2 = high;
				low += step;
				high += step;
			}
			tAIAdmiral *admiral = (tAIAdmiral *)g_p0090bed4->fn_00523574(field_0xa0);
			if (admiral)
			{
				for (j = 0; j < field_0x178; j++)
				{
					tObject_0051c81f_result found;
					found = admiral->fn_0051c81f(field_0xa4, true, (fn_005248f5_Range *)&field_0x182[j], false);
					if (found.field_0x0 != -1 && g_008e1060.fn_0042496f(found.field_0x0))
					{
						field_0x9c = found.field_0x0;
						for (int i = 0; i < field_0xf8; i++)
							field_0xfc[i]->vfunction2((int *)&field_0xac, field_0x9c);
						if (g_0085922a && g_008e1060.fn_0042496f(fShipID))
							fn_005191f9();
					}
				}
			}
			field_0x9c = target;
		}
	}
	else
		field_0x9c = -1;
}

// FUNCTION: STARFLEETOP 0x00518f59
float tAIOffensiveOfficer::fn_00518f59(int *param_1, int param_2)
{
	if (field_0x9c == -1)
		return 0.0f;
	fn_00518f89();
	return field_0xd0[param_1[1]][param_1[2]];
}

// Rates the four headings against the target by the sum of the officers' ratings, once for each
// value of the clock, and divides the sums by the highest.
// FUNCTION: STARFLEETOP 0x00518f89
void tAIOffensiveOfficer::fn_00518f89()
{
	if (g_00c7c148 != field_0xe0)
	{
		tObject_00528a11 selector(fShipID, 0, 0, field_0x9c, 0);
		field_0xe0 = g_00c7c148;
		int i;
		int j;
		for (i = 0; i < 1; i++)
			for (j = 0; j < 4; j++)
				field_0xd0[i][j] = 0.0f;
		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
		if (ship && field_0x9c != -1 && g_008e1060.fn_0042496f(field_0x9c)
			&& gObject_0096eca8.fn_0052944d(0.0f, (int *)&selector) <= 1000.0)
		{
			bool inFormation = field_0x17c && field_0x17c->fn_00525458(fShipID);
			selector.field_0x0 = fShipID;
			float best = 0.0f;
			for (i = 0; i < 1; i++)
			{
				for (j = 0; j < 4; j++)
				{
					selector.field_0x4 = i;
					selector.field_0x8 = j;
					fn_0051a009_list list;
					fn_00428cb5_owner *data = (fn_00428cb5_owner *)ship->fn_004156e3();
					fn_00519915(data, (int)&selector, field_0x9c, (fn_00519915_List *)&list);
					float total = 0.0f;
					for (int k = 0; k < field_0xf8; k++)
						total += ((c_00518f89_Officer *)field_0xfc[k])->vfunction11(&selector, field_0x9c, &list, inFormation);
					if (total > best)
						best = total;
					field_0xd0[selector.field_0x4][selector.field_0x8] = total;
				}
			}
			if (best > 0.0f)
			{
				for (i = 0; i < 1; i++)
					for (j = 0; j < 4; j++)
						field_0xd0[i][j] /= best;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00519130
void tAIOffensiveOfficer::fn_00519130(int param_1)
{
	if (field_0xa8 == param_1)
		return;
	if (field_0xa8 == 2)
	{
		for (int i = 0; i < field_0xf8; i++)
			if (field_0xfc[i])
				((tAIWeaponOfficer *)field_0xfc[i])->fn_005142a6(0);
	}
	field_0xa8 = param_1;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship)
	{
		if (field_0xa8 == 3)
			((tShipSystems *)ship->field_0xad4)->vfunction144(1);
		else if (field_0xa8 == 2)
		{
			for (int i = 0; i < field_0xf8; i++)
				if (field_0xfc[i])
					((tAIWeaponOfficer *)field_0xfc[i])->fn_005142a6(1);
		}
		else
			((tShipSystems *)ship->field_0xad4)->vfunction144(0);
	}
}

// FUNCTION: STARFLEETOP 0x005191f9
void tAIOffensiveOfficer::fn_005191f9()
{
	if (field_0x17c && !field_0x17c->fn_005253e8(fShipID, false))
		return;
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(field_0x9c);
	if (!ship || !target)
		return;
	if (gObject_0096eca8.fn_0052944d(0.0f, (int *)&field_0xac) >= 350.0f && ship->vfunction63() >= 10.0)
		return;
	if (ship->vfunction59() != -1)
		return;
	if (target->vfunction59() != -1)
	{
		fn_0051932c();
		return;
	}
	if (field_0xa8 != 1 && field_0xa8 != 3)
	{
		if (field_0xa8 == 2)
		{
			fn_00519895();
			if (!fn_0051949d())
				fn_0051959f();
		}
	}
	else
	{
		if (field_0xa8 == 1)
		{
			fn_004a9803_Object *marines = (fn_004a9803_Object *)((tShipSystems *)target->field_ad4)->vfunction84();
			if (marines && marines->fn_004380e2(false) > 0)
				((tShipSystems *)ship->field_ad4)->vfunction144(1);
			else
				((tShipSystems *)ship->field_ad4)->vfunction144(0);
		}
		fn_00519895();
		fn_0051959f();
	}
}

// HYPOTHESIS: fires the ship's weapons of types 8 to 14 at the entity whose ID the target's slot
// 58 returns, when it is within 20, until slot 113's results use up what its slot 22 returned.
// FUNCTION: STARFLEETOP 0x0051932c
void tAIOffensiveOfficer::fn_0051932c()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(field_0x9c);
	if (!ship || !target)
		return;
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_004249d3(target->vfunction59());
	if (!entity)
		return;
	int strength = entity->vfunction23();
	float distance = g_008e1060.mGetDistanceFromEntities(ship, entity);
	if (strength > 0 && distance <= 20.0f)
	{
		((tObject_0042496f *)ship)->fn_004168ff(field_0x9c);
		tBaseWeapon **weapons = (tBaseWeapon **)((tShipSystems *)ship->field_ad4)->vfunction58();
		for (int i = 0; i < 25; i++)
		{
			tBaseWeapon *weapon = weapons[i];
			if (weapon && weapon->fWeaponType >= 8 && weapon->fWeaponType <= 14
				&& ((tPhaserBank *)weapon)->fn_004e2aaa(strength, 0) >= distance
				&& weapon->vfunction136(0) == 0)
			{
				tObject_0042496f *owner = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
				owner->vfunction61();
				tObject_0043c0f2 *helm = owner->field_0xad4->vfunction80();
				if (helm)
					helm->fn_0043c0f2();
				strength -= weapon->vfunction114(distance, (int)entity, 0);
				if (strength <= 0)
					break;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00519854
void tAIOffensiveOfficer::vfunction5(tObject_00525081 *param_1)
{
	field_0x17c = param_1;
	for (int i = 0; i < field_0xf8; i++)
		field_0xfc[i]->vfunction5(field_0x17c);
}
