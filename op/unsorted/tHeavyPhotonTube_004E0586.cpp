#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tHeavyPhotonTube.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
// The original loads the damage to the firing ship from memory.
extern float g_007a77dc;

extern double g_00799f68;
// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot, as tPhaserA's does: a roll from the global's count
// and total, adjusted by the conditions below, and the range pick it.
// FUNCTION: STARFLEETOP 0x004e0586
int tHeavyPhotonTube::fn_004e0586()
{
	fn_0090be9c_type *source = g_0090be9c;
	int roll = (int)(source->vfunction7() * g_00799f68 / source->field_20);
	float range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(field_f4, 0);
	int step = roll + 1 + ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
	fn_004e5958_slot78_type *slot78 = ((fn_004e20f4_field2c_type *)field_2c)->vfunction78();
	if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
		step--;
	if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
		step--;
	int damage = fn_004e0819(step, (int)range);
	if (g_0092eabd)
	{
		fn_004e2b02_ship_type *owner = (fn_004e2b02_ship_type *)vfunction33();
		int shipID = -1;
		if (owner != 0)
			shipID = owner->field_1c;
		// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
		fn_004d8916(shipID, fTarget, field_f4, damage, (int)"Photon");
	}
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type *target = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	return damage;
}

// HYPOTHESIS: sends the create message of a shot, delayed by the angle 0x004d786e gives (param_1)
// and a roll of one to six. A hit from nearer than 20 also damages the firing ship. The symbol
// table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004e06cc
void tHeavyPhotonTube::fn_004e06cc(float param_1)
{
	tNetMsg_kCreateSeeker msg;
	int damage = fn_004e0586();
	msg.field_04 = fTarget;
	msg.field_08 = g_008e1060.mGetNextPlayerID();
	msg.field_0d = field_c4;
	msg.field_0c = fWeaponType;
	msg.field_0e = field_fc;
	msg.field_10 = damage;
	msg.field_12 = vfunction140();
	// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
	int32u roll = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
	double delay = roll * 50 + param_1 * 4.444f;
	gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), delay);
	if (field_f4 < 20.0f && damage > 0 && fWeaponType == 17)
	{
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		((tPhysicalEntity *)vfunction33())->vfunction27(vfunction37(), field_c8, g_007a77dc, seed, 0);
	}
}

// The three damage tables, seven columns to a row, and the seven ranges the columns start from.
// MATCH-ONLY: the ranges are floats read through an array of unknown size, as tFusionCannon's are;
// with tHeavyPhotonTube.cpp's scalar declaration the loop ends on the index, not the address.
extern unsigned char g_00856744[];
extern unsigned char g_00856770[];
extern unsigned char g_0085679c[];
extern unsigned char g_008567c8[];

// FUNCTION: STARFLEETOP 0x004e0819
int tHeavyPhotonTube::fn_004e0819(int step, int range)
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
		range -= 10;
		if (range < 10)
			range = 10;
		break;
	}
	while (range >= ((const float *)g_008567c8)[column])
	{
		column++;
		if (column >= 7)
			return 0;
	}
	int damage = 0;
	if (step > 6)
		return 0;
	int row = step - 1;
	switch ((unsigned char)field_fc)
	{
	case 3:
		damage = g_00856770[row * 7 + column];
		break;
	case 1:
		damage = g_0085679c[row * 7 + column];
		break;
	case 0:
		damage = g_00856744[row * 7 + column];
		break;
	}
	return damage;
}

// FUNCTION: STARFLEETOP 0x004e08e4
// FUNCTION: STARFLEETOP 0x004e08d8
// FUNCTION: STARFLEETOP 0x004e08ce
tHeavy_Photon_Creator g_Heavy_Photon_Creator;
