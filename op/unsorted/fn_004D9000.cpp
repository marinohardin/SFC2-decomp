#include "unsorted/tNetMsg_kCreateSeekerAtPoint.h"
#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tAntiDroneRack.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntity_Weapon.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"

extern tEntityMgr g_008e1060;
extern double g_0079a148;

// HYPOTHESIS: sends the create message for the shot at the target (param_2), unless param_3 is 1
// with a random amount in +0x10, 100 more against a weapon entity that is not a shuttle kind (0x31
// to 0x33). When param_3 is 0 and the amount is enough for the target, it tells the owner's team.
// The symbol table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004d962f
void tAntiDroneRack::fn_004d962f(int param_1, tPhysicalEntity *param_2, int param_3)
{
	tNetMsg_kCreateSeekerAtPoint msg;
	msg.fField04 = param_1;
	msg.fField0c = '9';
	msg.fField0d = 0;
	if (param_3 == 1)
		msg.fField10 = 0;
	else
	{
		fn_0090be9c_type *source = g_0090be9c;
		msg.fField10 = 1 - (int)((double)source->vfunction7() * g_0079a148 / (double)source->field_20);
		if (param_2->fClassification & 4)
		{
			// HYPOTHESIS: the field is read as an int, as in 0x004d8eda.
			int type = *(int *)((tEntity_Weapon *)param_2)->field_0x1bc;
			if (type != 0x31 && type != 0x32 && type != 0x33)
				msg.fField10 += 100;
		}
	}
	msg.fField14 = 0;
	tPoint3 out(0.0f, 0.0f, 0.0f);
	param_2->vfunction28(true)->mTransform(out, tPoint3(0.0f, 0.0f, 0.0f));
	msg.fPoint = out;
	msg.fField08 = g_008e1060.mGetNextPlayerID();
	gNetControl.mQueueMsg(&msg, 0xc, vfunction37(), 0.0);
	int strength = param_2->vfunction23() >> 6;
	if (param_3 == 0 && strength <= msg.fField10)
		gObject_0090be60->fn_00427648(param_2->fID, ((fn_004e2b02_ship_type *)vfunction33())->field_60);
}

// HYPOTHESIS: the object at +0x2c is the owning ship's tShipSystems, as tESG2 casts it.
// FUNCTION: STARFLEETOP 0x004d976a
bool tAntiDroneRack::vfunction134()
{
	if (((tShipSystems *)field_2c)->vfunction4() == 0)
		return false;

	return field_478 > 0 && field_10 > 0 && vfunction106() > 0 && vfunction64() && field_488 <= 0.0f;
}

// FUNCTION: STARFLEETOP 0x004d97c2
void tAntiDroneRack::vfunction100()
{
	tBaseWeapon::vfunction100();
	field_480 = field_484;
	field_488 = field_48c;
}

// FUNCTION: STARFLEETOP 0x004d97e4
float tTractorSystem::vfunction74(float param_1, float param_2)
{
	return param_1;
}

// FUNCTION: STARFLEETOP 0x004d97eb
void tAntiDroneRack::vfunction105(int param_1)
{
	tBaseWeapon::vfunction105(param_1);
	field_470 = field_104 + 1;
	int iVar2 = field_490 * field_470;
	field_47c = iVar2 * 2;
	field_478 = iVar2;
}

// FUNCTION: STARFLEETOP 0x004d9842
// FUNCTION: STARFLEETOP 0x004d9836
// FUNCTION: STARFLEETOP 0x004d982c
tAntiDroneRack6 g_AntiDroneRack6_Creator;
