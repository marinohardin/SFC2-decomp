#include "unsorted/tESG2.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tNetMsg_kCreateESG.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"

extern float g_007a6da0;	// 1.5f
extern const float g_007a6da4;	// 1.0f
extern tEntityMgr g_008e1060;
// HYPOTHESIS: a table of five bytes per row of vfunction151, indexed by a count of 1 to 5.
extern unsigned char g_00856303[];
float fn_004dda6f(int aValue);

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;	// 0x007a6d90

// HYPOTHESIS: raises the field of one bank: spends up to five points of the ship's power, starts
// the bank's two timers and sends the create message. The symbol table lists it under the
// message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004dcdde
int tESG2::fn_004dcdde(int param_1, int param_2)
{
	int row = vfunction151();
	float available = ((tShipSystems *)field_2c)->vfunction132();
	float round = kFloatToInt + available;
	int power = *(short *)&round;
	if (power > 5)
		power = 5;
	if (power == 0)
		return 0;
	// The original does not use the two results.
	vfunction106();
	vfunction150();
	((tShipSystems *)field_2c)->vfunction129(power);
	field_480[param_1] = g_007a6da0;
	field_490[param_1] = g_007a6da4 + fn_004dda6f((unsigned char)((vfunction33_result *)((tShipSystems *)field_2c)->vfunction108())->fn_0041021f());
	field_4b0[param_1] = row;
	fn_004dc24e(param_1);
	tNetMsg_kCreateESG msg;
	int damage = g_00856303[power + row * 5];
	field_4a0[param_1] = damage;
	field_4c0 = 1;
	msg.field_04 = param_2;
	msg.field_08 = g_008e1060.mGetNextPlayerID();
	msg.field_0c = field_c4;
	msg.field_0d = field_fc;
	msg.field_10 = damage;
	msg.field_14 = 8;
	msg.field_18 = vfunction155();
	field_470[param_1] = msg.field_08;
	gNetControl.mQueueMsg(&msg, 8, vfunction37(), 0.0);
	field_46 = 1;
	return damage;
}

// HYPOTHESIS: field_490 is the time each field has left and field_480 the time each bank has to
// recharge. A field in its first moments is dropped when the ship's slot 79 object says so, or
// when the ship is held or its slot 43 test is true.
// FUNCTION: STARFLEETOP 0x004dcf2c
void tESG2::vfunction39(float param_1)
{
	tRepairableShipSystem::vfunction39(param_1);
	static fn_0040ce21_type marker("ESG Boyd");
	if (!field_4f1)
	{
		field_4f1 = 1;
		vfunction148();
	}
	int i = 0;
	if (field_4c0)
		field_4c0 = 0;
	int total = vfunction11();
	int count = vfunction106();
	// HYPOTHESIS: field_2c is the ship's tShipSystems, as in tESG2::vfunction80.
	if ((field_490[0] > 0.0f && field_490[0] <= g_007a6da4 + fn_004dda6f((unsigned char)((vfunction33_result *)((tShipSystems *)field_2c)->vfunction108())->fn_0041021f()) * 0.25f)
		|| (field_490[1] > 0.0f && field_490[1] <= g_007a6da4 + fn_004dda6f((unsigned char)((vfunction33_result *)((tShipSystems *)field_2c)->vfunction108())->fn_0041021f()) * 0.25f))
	{
		fn_owner_slot79_result *other = (fn_owner_slot79_result *)((tShipSystems *)field_2c)->vfunction80();
		if (other != 0 && other->fn_0043c019())
			fn_004dc734();
		if (field_2c != 0
			&& (((tPhysicalEntity *)((tShipSystems *)field_2c)->vfunction108())->vfunction59() >= 0
				|| ((tShipSystems *)field_2c)->vfunction44() == true))
			fn_004dc734();
	}
	if (total == 1)
	{
		if (count == 0 && field_490[0] > 0.0f)
		{
			field_4a0[0] = 0;
			field_490[0] = 0.0f;
		}
	}
	if (total == 2)
	{
		if (count == 0)
		{
			if (field_490[0] > 0.0f)
			{
				field_4a0[0] = 0;
				field_490[0] = 0.0f;
			}
			if (field_490[1] > 0.0f)
			{
				field_4a0[1] = 0;
				field_490[1] = 0.0f;
			}
		}
		if (count == 1 && field_490[0] > 0.0f && field_490[1] > 0.0f)
		{
			field_4a0[1] = 0;
			field_490[1] = 0.0f;
		}
	}
	for (; i < total; i++)
	{
		if (field_490[i] > 0.0f)
		{
			field_490[i] -= param_1;
			if (field_490[i] < 0.0f)
			{
				field_490[i] = 0.0f;
				field_4a0[i] = 0;
			}
		}
		if (i < count && field_480[i] > 0.0f && field_490[i] <= 0.0f)
		{
			field_480[i] -= param_1;
			if (field_480[i] < 0.0f)
				field_480[i] = 0.0f;
		}
		if (field_4a0[i] <= 0 || field_490[i] <= 0.0f)
		{
			field_490[i] = 0.0f;
			fn_004dc24e(i);
		}
	}
	field_3c = count > 0 ? (g_007a6da0 - field_480[0]) / g_007a6da0 * field_38 : 0.0f;
	fSecondCharge = count > 1 ? (g_007a6da0 - field_480[1]) / g_007a6da0 * field_38 : 0.0f;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004dd1e4 _$E3
