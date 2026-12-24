#include "unsorted/tPhotonTube.h"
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
// The range vfunction119 returns, and the damage to the firing ship vfunction120 returns by mode.
extern float g_007a8a28;
extern const float g_007a8a2c;
extern const float g_007a8a30;

extern double g_0079a148;
// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot, as tDisruptorTube's 0x004da331 does. The step
// adjustment comes from slot 111 with the ship's own ID when the ship passes the 0x00419c87 test.
// FUNCTION: STARFLEETOP 0x004e6c3f
int tPhotonTube::fn_004e6c3f()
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
	int damage = fn_004e6f66(step, (int)range);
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
// and a roll of one to six. A hit from nearer than 20 also damages the firing ship, by the mode
// of the shot. The symbol table lists it under the message's destructor, but it only has a local
// of that type.
// FUNCTION: STARFLEETOP 0x004e6dc6
void tPhotonTube::fn_004e6dc6(float param_1)
{
	tNetMsg_kCreateSeeker msg;
	int damage = fn_004e6c3f();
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
	if (field_f4 < g_007a8a28 && damage > 0 && fWeaponType == 15)
	{
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		unsigned char mode = field_fc;
		switch (mode)
		{
		case 0:
			((tPhysicalEntity *)vfunction33())->vfunction27(vfunction37(), field_c8, g_007a8a2c, seed, 0);
			break;
		case 1:
			((tPhysicalEntity *)vfunction33())->vfunction27(vfunction37(), field_c8, g_007a8a30, seed, 0);
			break;
		}
	}
}

// The four damage tables, seven columns to a row, and the seven ranges the columns start from.
extern unsigned char g_00857058[];
extern unsigned char g_00857084[];
extern unsigned char g_008570b0[];
extern unsigned char g_008570dc[];
extern unsigned char g_00857108[];

// FUNCTION: STARFLEETOP 0x004e6f66
int tPhotonTube::fn_004e6f66(int step, int range)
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
	while (range >= ((const float *)g_00857108)[column])
	{
		column++;
		if (column >= 7)
			return 0;
	}
	int damage = 0;
	if (step > 6)
		return 0;
	int row = step - 1;
	if (fWeaponType != 16)
	{
		switch ((unsigned char)field_fc)
		{
		case 3:
			damage = g_008570b0[row * 7 + column];
			break;
		case 1:
			damage = g_008570dc[row * 7 + column];
			break;
		case 0:
			damage = g_00857058[row * 7 + column];
			break;
		}
	}
	else
		damage = g_00857084[row * 7 + column];
	return damage;
}
