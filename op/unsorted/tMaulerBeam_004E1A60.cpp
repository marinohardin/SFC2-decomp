#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tMaulerBeam.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/fn_004e20f4_field2c_type.h"

extern tEntityMgr g_008e1060;
extern double g_00799f68;
extern const float g_007a7d34;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: the colour of the warning's text, as in tESG2.cpp.
extern const unsigned char g_007a7d10[];

// The upper ends of the three ranges and the share of the power each of them gives.
extern const float g_007a7d14;
extern const float g_007a7d18;
extern const float g_007a7d1c;
extern const float g_007a7d20;
extern const float g_007a7d24;
extern const float g_007a7d28;

// MATCH-ONLY: the constant switch, whose case 1 is never taken, emits no code. It makes VC6 keep the
// multiplication and the return after the first range, with the other two jumping back to them.
// FUNCTION: STARFLEETOP 0x004e1a60
int tMaulerBeam::fn_004e1a60()
{
	if (fTarget == -1)
		return 0;

	int power = (int)fn_004e171a();
	float range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(field_f4, 0);
	float share;
	switch (0)
	{
	default:
		if (range <= g_007a7d14)
		{
			share = g_007a7d20;
	case 1:
		L_share:
			return (int)(power * share);
		}
		if (range <= g_007a7d18)
		{
			share = g_007a7d24;
			goto L_share;
		}
		if (range < g_007a7d1c)
		{
			share = g_007a7d28;
			goto L_share;
		}
	}
	return 0;
}

// HYPOTHESIS: sends the create message of a shot, delayed by the frame time and the angle
// 0x004d786e gives (param_1), after emptying the charge and starting the wait in field_470. The
// symbol table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004e1ae2
void tMaulerBeam::fn_004e1ae2(float param_1)
{
	int damage = fn_004e181f();
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type *target = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	// HYPOTHESIS: field_2c is the ship's systems; slot 90 gives one of them, or null.
	tIndividualShipSystem *system = (tIndividualShipSystem *)((tShipSystems *)field_2c)->vfunction91();
	if (system != 0)
		system->vfunction80();
	field_3c = 0.0f;
	field_470 = g_007a7d34;
	tNetMsg_kCreateDirect msg;
	msg.field_0x4 = fTarget;
	msg.field_0x8 = g_008e1060.mGetNextPlayerID();
	msg.field_0xd = field_c4;
	msg.field_0xc = (unsigned char)fWeaponType;
	msg.field_0xe = field_fc;
	msg.field_0x10 = damage;
	msg.field_0x14 = (unsigned char)vfunction140();
	fn_0090be9c_type *source = g_0090be9c;
	unsigned int count = source->vfunction7();
	unsigned int frame = (int)(count * g_00799f68 / source->field_20);
	gNetControl.mQueueMsg(&msg, 6, vfunction37(), param_1 * 3.0f + (frame + 1) * 50);
}

// FUNCTION: STARFLEETOP 0x004e1c06
int tMaulerBeam::vfunction136(char param_1)
{
	if (!vfunction134())
		return 8;
	// HYPOTHESIS: field_2c is the ship's systems, as 0x0043e78a reads its own.
	fn_owner_slot79_result *other = ((fn_owner_type *)field_2c)->vfunction80();
	if (other != 0 && other->fn_0043c019())
	{
		int id = ((fn_owner_type *)field_2c)->vfunction108()->field_1c;
		if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
			g_0096908c->vfunction6("ErraticMauler", (long)g_007a7d10, 0.25f);
		return 4;
	}
	bool fired = false;
	int result;
	int count = 0;
	while ((result = fn_004d87e3(0)) == 0x200)
	{
		if (field_3c < field_38 || vfunction106() <= 0)
		{
			result = 8;
			break;
		}
		if (fTarget == -1)
		{
			result = 0x40;
			break;
		}
		if (!vfunction132(0))
		{
			result = 4;
			break;
		}
		if (!vfunction64())
		{
			result = 0x20;
			break;
		}
		int status = vfunction133();
		if (status != 0)
		{
			result = (status >= 0) + 1;
			break;
		}
		float value = fn_004d786e();
		vfunction103();
		fn_004e1ae2(value);
		fired = true;
		vfunction65(field_fc);
		vfunction147();
		++count;
		if (!param_1 || count >= 5)
			break;
	}
	if (fired)
		return 0;
	else
		return result;
}

// FUNCTION: STARFLEETOP 0x004e1da2
// FUNCTION: STARFLEETOP 0x004e1d96
// FUNCTION: STARFLEETOP 0x004e1d8c
tMauler_Creator g_Mauler_Creator;
