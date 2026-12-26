//	fn_00516000.cpp: free functions of the page at 0x00516000 whose unit is not known.
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tObject_0096eca8.h"

extern tEntityMgr g_008e1060;
extern const float g_0079707c; // 0.1f, as tAIHelmOfficer.cpp declares it

// HYPOTHESIS: whether an angle (0x2000 to a turn) lies between two others, wrapping around
// the circle. It returns int (all of eax is set) while its caller in tAIHelmOfficer.cpp tests
// only al, so the two were compiled in different units; C linkage lets both name it.
extern "C" int fn_005166ed(short param_1, short param_2, short param_3);

// FUNCTION: STARFLEETOP 0x005166ed
int fn_005166ed(short param_1, short param_2, short param_3)
{
	if (param_1 < 0)
		param_1 += 0x2000;
	if (param_2 < 0 && param_1 > 0x1800)
		param_1 -= 0x2000;
	if (param_3 >= 0x2000 && param_1 < 0x800)
		param_1 += 0x2000;
	if (param_1 >= param_2 && param_1 <= param_3)
		return 1;
	return 0;
}

// HYPOTHESIS: the class and its callers are not known; -1 at +0x54 means there is nothing at +0x8c.
class fn_00516db6_owner
{
public:
	char *fn_00516db6();

	char	pad_0000[0x54];
	int		field_54;
	char	pad_0058[0x34];
	char	field_8c;
};

// FUNCTION: STARFLEETOP 0x00516db6
char *fn_00516db6_owner::fn_00516db6()
{
	if (field_54 != -1)
		return &field_8c;
	return 0;
}

// HYPOTHESIS: the floats from 0x12c are indexed as rows of four headings.
// FUNCTION: STARFLEETOP 0x00516dc6
float tAIHelmOfficer::fn_00516dc6(int param_1, int param_2, int *param_3)
{
	if (field_0x18 == 3)
	{
		*param_3 = 0;
		return 0.0f;
	}
	fn_00516e2a();
	int index = param_2 + param_1 * 4;
	if ((&field_0x12c)[index] < 0.0f)
	{
		*param_3 = 2;
		return 0.0f;
	}
	*param_3 = field_0x50 != 0;
	return (&field_0x12c)[index];
}

// HYPOTHESIS: asks the power object for the speed at 0x3c: up to the speed at 0x10 (or 8) from
// column 4, the rest from column 3.
// FUNCTION: STARFLEETOP 0x00516e2a
void tAIHelmOfficer::fn_00516e2a()
{
	if (field_0x128)
		return;
	if (field_0x18 == 3)
	{
		for (int i = 0; i < 4; i++)
			(&field_0x12c)[i] = 0;
		field_0x128 = true;
		return;
	}
	if (field_0x18 == 1)
		fn_00516f9b();
	else if (field_0x144 >= 0.0f)
		field_0x3c = field_0x144;
	fn_0051729a(field_0x18 && gObject_008e1060.fn_lookup(field_0x54));
	if (field_0x1c && !field_0x50)
		field_0x8->fn_00523c41(2);
	else
		field_0x8->fn_00523c41(1);
	if (field_0x3c < field_0x10)
		field_0x3c = field_0x10;
	if (field_0x10 == 0.0)
	{
		if (field_0x3c >= 8.0 && (!field_0x140 || !field_0x140->fn_00525228(field_0x20)))
		{
			field_0x8->fn_005238d7(4, field_0x48 * 8.0, 0, field_0xc, 0);
			field_0x8->fn_005238d7(3, (field_0x3c - 8.0) * field_0x48, 0, field_0xc, 0);
		}
		else
		{
			field_0x8->fn_005238d7(4, field_0x48 * field_0x3c, 0, field_0xc, 0);
			field_0x8->fn_005238d7(3, 0.0f, 0, field_0xc, 0);
		}
	}
	else
	{
		field_0x8->fn_005238d7(4, field_0x4c, 0, field_0xc, 0);
		field_0x8->fn_005238d7(3, (field_0x3c - field_0x10) * field_0x48, 0, field_0xc, 0);
	}
	field_0x128 = true;
}

// HYPOTHESIS: counts up to 3 updates of the target lying astern at a distance before it sets the
// flag at 0x1c (and back down to clear it), then chooses the speed at 0x3c, at most the highest.
// FUNCTION: STARFLEETOP 0x00516f9b
void tAIHelmOfficer::fn_00516f9b()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(field_0x20);
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(field_0x54);
	if (!target)
	{
		field_0x54 = -1;
		field_0x18 = 0;
		return;
	}
	float distance = gObject_0096eca8.fn_0052944d(0.0f, (int *)field_0x98_array);
	short angle = gObject_0096eca8.fn_00528ed7(field_0x54, field_0x20);
	if (field_0x1c == 0)
	{
		if (angle > 0xc00 && angle < 0x1400 &&
			(field_0x40 + 2.0f < distance || distance > 150.0f))
		{
			if (field_0x44 >= 3 && distance > 80.0f)
			{
				field_0x1c = 1;
				field_0x44 = 0;
			}
			else if (field_0x44 < 3)
				field_0x44++;
		}
		else if (field_0x44 > 0)
			field_0x44--;
	}
	else
	{
		if (angle > 0xc00 && angle < 0x1400 && distance >= 80.0f)
		{
			if (field_0x44 < 0)
				field_0x44++;
		}
		else
			field_0x44--;
		if (field_0x44 <= -3)
		{
			field_0x1c = 0;
			field_0x44 = 0;
		}
	}
	field_0x40 = distance;
	if (field_0x144 >= 0.0f)
		field_0x3c = field_0x144;
	else if (field_0x68)
		field_0x3c = target->vfunction63() * 0.1;
	else if (field_0x1c == 0)
	{
		field_0x3c = target->vfunction63() * g_0079707c + 5.0f;
		if (field_0x6c == 2 || field_0x6c == 4 || field_0x6c == 3)
			field_0x3c += 5.0f;
		if (distance > 200.0f && field_0x3c < 20.0f)
			field_0x3c = 20.0f;
		if (ship && (((tEntityShip *)ship)->fn_00419c87() || ship->field_0x874 == 1))
		{
			// The original uses neither call's result.
			ship->vfunction12();
			ship->field_0xad4->vfunction165();
			if (distance > 30.0 && field_0x13c == 0xb)
				field_0x3c = field_0x14;
		}
	}
	else
		field_0x3c = 31.0f;
	if (field_0x3c > field_0x14)
		field_0x3c = field_0x14;
}
