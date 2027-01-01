#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDisruptorTube.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
// The original loads these two from memory: 1.0f and 2.0f.
extern const float g_007a679c;
extern const float g_007a67a0;

extern double g_0079a148;
// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot, as tFusionCannon's does. The step adjustment
// comes from slot 111 with the ship's own ID when the ship passes the 0x00419c87 test.
// FUNCTION: STARFLEETOP 0x004da331
int tDisruptorTube::fn_004da331()
{
	fn_0090be9c_type *source = g_0090be9c;
	int step = 1 - (int)(source->vfunction7() * g_0079a148 / source->field_20);
	float range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(field_f4, 0);
	tEntityShip *ship = (tEntityShip *)vfunction33();
	int shift;
	if (ship && ship->fn_00419c87())
	{
		fn_004e20f4_field2c_type *systems = (fn_004e20f4_field2c_type *)field_2c;
		shift = systems->vfunction111(systems, ship->vfunction12());
	}
	else
		shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
	step += shift;
	fn_004e5958_slot78_type *slot78 = ((fn_004e20f4_field2c_type *)field_2c)->vfunction78();
	if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
		step--;
	if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
		step--;
	int damage = fn_004da651(step, range);
	if (g_0092eabd)
	{
		fn_004e2b02_ship_type *owner = (fn_004e2b02_ship_type *)vfunction33();
		int shipID = -1;
		if (owner != 0)
			shipID = owner->field_1c;
		// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
		fn_004d8916(shipID, fTarget, field_f4, damage, (int)"Disruptor");
	}
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type *target = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	return damage;
}

// HYPOTHESIS: sends the create messages of a shot's three bolts, 75 apart in time and delayed by
// the angle 0x004d786e gives (param_1) and a roll of one to six; the first carries the damage and
// the others -1, or all carry 0 after a miss. A hit from nearer than 10 also damages the firing
// ship, except from weapon 0x1b. The symbol table lists it under the message's destructor, but it
// only has a local of that type.
// FUNCTION: STARFLEETOP 0x004da4b6
void tDisruptorTube::fn_004da4b6(float param_1)
{
	int damage = fn_004da331();
	int left = damage;
	tNetMsg_kCreateSeeker msg;
	// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence: slot 6 is mQuickGet and +0x20
	// fLargestValue.
	int roll = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
	float offset = roll * 50;
	float travel = param_1 * 5.1f;
	for (int delay = 0; delay < 225; delay += 75)
	{
		msg.field_04 = fTarget;
		msg.field_08 = g_008e1060.mGetNextPlayerID();
		msg.field_0d = field_c4;
		msg.field_0c = fWeaponType;
		msg.field_0e = field_fc;
		if (left > 0 || left == -1)
		{
			msg.field_10 = left;
			left = -1;
		}
		else
			msg.field_10 = 0;
		msg.field_12 = vfunction140();
		gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), delay + travel + offset);
	}
	if (field_f4 < 10.0f && damage > 0 && fWeaponType != 0x1b)
	{
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		float feedback = field_fc == 1 ? g_007a67a0 : g_007a679c;
		((tPhysicalEntity *)vfunction33())->vfunction27(vfunction37(), field_c8, feedback, seed, 0);
	}
}

extern float g_007962f8;	// 10.0f

// HYPOTHESIS: byte tables with nine columns, as tDisruptorTube's slot 114 (0x004d9ca6) indexes
// them, and the nine ranges that the columns start from.
extern unsigned char g_00855ca4[][9];
extern unsigned char g_00855cdc[][9];
extern unsigned char g_00855d14[][9];
extern unsigned char g_00855d4c[][9];
extern unsigned char g_00855d84[][9];
extern unsigned char g_00855dbc[][9];
extern unsigned char g_00855df4[][9];
extern unsigned char g_00855e2c[][9];
extern unsigned char g_00855e64[][9];
extern unsigned char g_00855e9c[];

// FUNCTION: STARFLEETOP 0x004da651
int tDisruptorTube::fn_004da651(int step, float range)
{
	int column = 0;
	switch (field_100)
	{
	case 1:
		step--;
		if (step < 0)
			step = 0;
		break;
	case 2:
		step--;
		if (step < 0)
			step = 0;
		if (field_fc != 1)
		{
			range -= g_007962f8;
			if (range < g_007962f8)
				range = g_007962f8;
		}
		break;
	}
	while (range >= ((const float *)g_00855e9c)[column])
	{
		column++;
		if (column >= 9)
			return 0;
	}
	int damage = 0;
	if (step > 6)
		return 0;
	int row = step - 1;
	switch (fWeaponType)
	{
	case 0x17:
		if (field_fc == 0)
			damage = g_00855ca4[row][column];
		else if (field_fc == 1)
			damage = g_00855d14[row][column];
		break;
	case 0x18:
		if (field_fc == 0)
			damage = g_00855d4c[row][column];
		else if (field_fc == 1)
			damage = g_00855d84[row][column];
		break;
	case 0x19:
		if (field_fc == 0)
			damage = g_00855dbc[row][column];
		else if (field_fc == 1)
			damage = g_00855df4[row][column];
		break;
	case 0x1a:
		if (field_fc == 0)
			damage = g_00855e2c[row][column];
		else if (field_fc == 1)
			damage = g_00855e64[row][column];
		break;
	case 0x1b:
		damage = g_00855cdc[row][column];
		break;
	}
	return damage;
}

// FUNCTION: STARFLEETOP 0x004da7db
// FUNCTION: STARFLEETOP 0x004da7cf
// FUNCTION: STARFLEETOP 0x004da7c5
tDisruptor1_Creator g_Disruptor1_Creator;
