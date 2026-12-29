// Unit:      unsorted/tPPD_004EACA8.cpp
#include "unsorted/tPPD.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004255b5_class.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"

extern tEntityMgr g_008e1060;
extern fn_004255b5_class gObject_008f5170;
extern double g_00799f68;
extern double g_0079a148;
extern const float g_00798378;

// HYPOTHESIS: seven range limits, the highest roll that hits by range, and the damage by range.
extern const float g_00857510[];
extern unsigned char g_00857500[];
extern unsigned char g_00857508[];

// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: the damage of the pulse with the given index. Once a pulse has hit, the later ones
// of its series hit too, until the shift of the roll grows; the roll is of two dice.
// FUNCTION: STARFLEETOP 0x004eaca8
int tPPD::fn_004eaca8(int aIndex)
{
	tEntity *owner = (tEntity *)vfunction33();
	tEntity *target = g_008e1060.mFindID(targets.field_4ac[aIndex]);
	float distance = g_008e1060.mGetDistanceFromEntities(owner, target);
	int damage = 0;
	if (aIndex < 0 || aIndex >= 4)
		return 0;
	if (((tShipSystems *)field_2c)->vfunction43() && target != 0
		&& gObject_008f5170.fn_00425a18(target, owner, 1) && vfunction132((int)target))
	{
		int shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
		if (values.field_49c[aIndex] < shift)
		{
			flags.field_498[aIndex] = 0;
			values.field_49c[aIndex] = shift;
		}
		if (!flags.field_498[aIndex])
		{
			float range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(distance, 0);
			fn_0090be9c_type *source = g_0090be9c;
			int roll = (int)(source->vfunction7() * g_00799f68 / source->field_20);
			source = g_0090be9c;
			int step = roll - (int)(source->vfunction7() * g_0079a148 / source->field_20) + 2 + shift;
			fn_004e5958_slot78_type *slot78 = ((fn_004e20f4_field2c_type *)field_2c)->vfunction78();
			if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
				step--;
			if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
				step--;
			int column = 0;
			while (range >= g_00857510[column])
			{
				column++;
				if (column >= 7)
					break;
			}
			if (column < 7 && step <= g_00857500[column])
				flags.field_498[aIndex] = 1;
		}
	}
	else
		flags.field_498[aIndex] = 0;
	if (flags.field_498[aIndex])
	{
		if (field_fc == 1 && distance >= g_00798378)
			flags.field_498[aIndex] = 0;
		else
		{
			int column = 0;
			while (distance >= g_00857510[column])
			{
				column++;
				if (column >= 7)
					return 0;
			}
			damage = g_00857508[column];
			if (damage != 0 && g_0092eabd)
			{
				fn_004e2b02_ship_type *ship = (fn_004e2b02_ship_type *)vfunction33();
				int shipID = -1;
				if (ship != 0)
					shipID = ship->field_1c;
				// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
				fn_004d8916(shipID, targets.field_4ac[aIndex], distance, damage, (int)"PPD");
			}
		}
	}
	if (targets.field_4ac[aIndex] != 0)
	{
		// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
		fn_004e2b02_ship_type *entity = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(targets.field_4ac[aIndex]);
		if (entity != 0 && entity->vfunction32())
			damage = vfunction101(damage, fTarget);
	}
	return damage;
}

#include "unsorted/fn_0090bed8_type.h"

extern double g_0090bef0;	// HYPOTHESIS: the game's clock, in seconds

// HYPOTHESIS: queues one more pulse: the states of the four pulses move down one and the last is
// filled in, with its time from the argument (the range) and a random number of 50 ms steps.
// FUNCTION: STARFLEETOP 0x004eafa6
void tPPD::fn_004eafa6(float param_1)
{
	int i;
	for (i = 0; i < 3; i++)
	{
		field_471[i] = field_471[i + 1];
		field_478[i] = field_478[i + 1];
		flags.field_498[i] = flags.field_498[i + 1];
		values.field_49c[i] = values.field_49c[i + 1];
		targets.field_4ac[i] = targets.field_4ac[i + 1];
	}
	field_471[3] = (int)(field_3c * -0.5f);
	fn_0090be9c_type *source = g_0090be9c;
	unsigned int frame = (int)(source->vfunction7() * g_00799f68 / source->field_20);
	// HYPOTHESIS: the first member of the object at 0x0090bed8 is the game speed, a float.
	double delay = (param_1 * 5.1f + (frame + 1) * 50) * 0.001 / *(float *)&g_0090bed8;
	double now = g_0090bef0;
	field_478[3] = now + delay;
	values.field_49c[3] = ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
	targets.field_4ac[i] = fTarget;
}
