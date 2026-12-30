#include "unsorted/tNetMsg_kCreateDirect.h"

extern char g_0083d06c[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004197b3
const tNetMsg::tMapItem *tNetMsg_kCreateDirect::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d06c;
}

#include "unsorted/tPhaserBank.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"

extern tEntityMgr g_008e1060;
extern double g_00799f68;
extern double g_0079a148;
extern float g_007962f8;	// 10.0f
extern float g_007962fc;	// 20.0f
// HYPOTHESIS: the recovery time of each type of phaser, as tPhaserBank's 0x004e2243 reads them.
extern float g_007a7fa8;
extern float g_007a7fac;
extern float g_007a7fb0;
extern float g_007a7fb4;
extern float g_007a7fbc;
// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: sorts the recovery timers of the banks into ascending order.
// FUNCTION: STARFLEETOP 0x004e340e
void tPhaserBank::fn_004e340e()
{
	int n = vfunction106();
	for( int i = 0; i < n; i++ )
	{
		for( int j = i + 1; j < n; j++ )
		{
			if( field_470[i] > field_470[j] )
				fn_004d871f( &field_470[i], &field_470[j] );
		}
	}
}

// HYPOTHESIS: fires the current bank at the entity with the ID param_1 (or, when it is negative, at
// the target and the range stored at 0xf4) and returns the damage, as tPhaserXBank's 0x004e5958.
// FUNCTION: STARFLEETOP 0x004e3598
int tPhaserBank::fn_004e3598(int param_1, int param_2)
{
	fn_0090be9c_type *source = g_0090be9c;
	int step = 1 - (int)((double)source->vfunction7() * g_0079a148 / (double)source->field_20);
	tEntityShip *ship = (tEntityShip *)vfunction33();
	if (ship && ship->fn_00419c87())
		((fn_004e2b02_ship_type *)ship)->vfunction58();
	((fn_004e20f4_field2c_type *)field_2c)->vfunction84();
	float range;
	int shift;
	if (param_1 < 0)
	{
		range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(field_f4, 0);
		int targetID = fTarget;
		shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction111((fn_004e20f4_field2c_type *)field_2c, targetID);
	}
	else
	{
		int fromID = vfunction33()->field_1c;
		range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(g_008e1060.mGetDistanceFromEntities(fromID, param_1), 0);
		shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction111((fn_004e20f4_field2c_type *)field_2c, param_1);
	}
	fn_004e5958_slot78_type *slot78 = ((fn_004e20f4_field2c_type *)field_2c)->vfunction78();
	if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
		step--;
	if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
		step--;
	switch (field_100)
	{
	case 1:
		step--;
		if (step < 1)
			step = 1;
		break;
	case 2:
		step--;
		if (step < 1)
			step = 1;
		range -= g_007962f8;
		if (range < g_007962fc)
			range = 20.0f;
		break;
	}
	int damage = 0;
	int shipID = -1;
	if (g_0092eabd && ship != 0)
		shipID = ((fn_004e2b02_ship_type *)ship)->field_1c;
	switch (fWeaponType)
	{
	case 12:
	case 13:
		step += shift;
		((fn_004e20f4_field2c_type *)field_2c)->vfunction115(field_38 * 0.25f);
		if (fWeaponType == 13)
			damage = dc_GetPhaserG2Damage(step, (int)range);
		else
			damage = dc_GetPhaser3Damage(step, (int)range);
		// MATCH-ONLY: the casts; 0x004d8916 is claimed with its text parameter as an int.
		if (g_0092eabd)
			fn_004d8916(shipID, fTarget, range, damage, (int)"PhaserG");
		field_480[field_4c8 * 4] = g_007a7fb4;
		field_4c0 = true;
		break;
	case 11:
		((fn_004e20f4_field2c_type *)field_2c)->vfunction115(field_38);
		damage = dc_GetPhaser4Damage(shift + step, (int)range);
		if (g_0092eabd)
			fn_004d8916(shipID, fTarget, range, damage, (int)"Phaser4");
		field_470[field_4c8] = g_007a7fbc;
		field_4c0 = true;
		break;
	case 10:
		((fn_004e20f4_field2c_type *)field_2c)->vfunction115(field_38);
		damage = dc_GetPhaser3Damage(shift + step, (int)range);
		if (g_0092eabd)
			fn_004d8916(shipID, fTarget, range, damage, (int)"Phaser3");
		field_470[field_4c8] = g_007a7fb0;
		field_4c0 = true;
		break;
	case 9:
		((fn_004e20f4_field2c_type *)field_2c)->vfunction115(field_38);
		damage = dc_GetPhaser2Damage(shift + step, (int)range);
		if (g_0092eabd)
			fn_004d8916(shipID, fTarget, range, damage, (int)"Phaser2");
		field_470[field_4c8] = g_007a7fac;
		field_4c0 = true;
		break;
	case 8:
		((fn_004e20f4_field2c_type *)field_2c)->vfunction115(field_38);
		damage = dc_GetPhaser1Damage(shift + step, (int)range);
		if (g_0092eabd)
			fn_004d8916(shipID, fTarget, range, damage, (int)"Phaser1");
		field_470[field_4c8] = g_007a7fa8;
		field_4c0 = true;
		break;
	}
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type *target = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	return damage;
}

// HYPOTHESIS: sends the create message for the bank's shot to its target, delayed by the
// frame time plus three times the argument, as tPhaserB's 0x004e5022.
// FUNCTION: STARFLEETOP 0x004e3b3e
void tPhaserBank::fn_004e3b3e(float param_1)
{
	int value = fn_004e3598(-1, 0);
	tNetMsg_kCreateDirect msg;
	msg.field_0x4 = fTarget;
	msg.field_0x8 = g_008e1060.mGetNextPlayerID();
	// MATCH-ONLY: the byte at +0xc4 lies in tBaseWeapon's unnamed padding.
	msg.field_0xd = field_c4;
	msg.field_0xc = (unsigned char)fWeaponType;
	msg.field_0xe = field_fc;
	msg.field_0x10 = value;
	msg.field_0x14 = (unsigned char)vfunction140();
	fn_0090be9c_type *source = g_0090be9c;
	unsigned int count = source->vfunction7();
	unsigned int frame = (int)(count * g_00799f68 / source->field_20);
	gNetControl.mQueueMsg(&msg, 6, vfunction37(), param_1 * 3.0f + (frame + 1) * 50);
}
