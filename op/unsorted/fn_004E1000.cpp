#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tHellbore.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;

// HYPOTHESIS: seven range limits and the three damage tables of tHellbore.
extern unsigned char g_00856890[];	// seven floats, as 0x004e0cef passes them
extern unsigned char g_00856870[];	// the highest roll that hits, by range
extern unsigned char g_00856878[];
extern unsigned char g_00856880[];
extern unsigned char g_00856888[];
extern float g_007962f8;	// 10.0f

// HYPOTHESIS: sends the create message of a shot, delayed by the angle 0x004d786e gives (param_1)
// and a roll of one to six. A hit from nearer than 10 also damages the firing ship. The symbol
// table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004e1098
void tHellbore::fn_004e1098(float param_1)
{
	tNetMsg_kCreateSeeker msg;
	int damage = fn_004e0ea5();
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
	if (field_f4 < 10.0f && damage > 0 && fWeaponType == 21 && field_fc == 1)
	{
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		((tPhysicalEntity *)vfunction33())->vfunction27(vfunction37(), field_c8, 6, seed, 3);
	}
}

// FUNCTION: STARFLEETOP 0x004e11e4
int tHellbore::fn_004e11e4(int roll, float range)
{
	int column = 0;
	switch (field_100)
	{
	case 1:
		roll--;
		if (roll < 0)
			roll = 0;
		break;
	case 2:
		roll--;
		if (roll < 0)
			roll = 0;
		if (field_fc != 1)
		{
			range -= g_007962f8;
			if (range < g_007962f8)
				range = g_007962f8;
		}
		break;
	}
	while (range >= ((const float *)g_00856890)[column])
	{
		column++;
		if (column >= 7)
			return 0;
	}
	int damage = 0;
	if (fWeaponType == 21)
	{
		switch ((unsigned char)field_fc)
		{
		case 0:
			damage = g_00856878[column];
			break;
		case 1:
			damage = g_00856888[column];
			break;
		}
	}
	else
		damage = g_00856880[column];
	if (roll > g_00856870[column])
		damage = -damage;
	return damage;
}

// HYPOTHESIS: the damage at a range, by the range's band; the meaning of the two flags is not known.
// FUNCTION: STARFLEETOP 0x004e12a0
int fn_004e12a0(float range, char param_2, char param_3)
{
	int i = 0;
	while (range >= ((const float *)g_00856890)[i])
	{
		if (++i >= 7)
			return 0;
	}
	if (!param_3)
	{
		if (param_2)
			return g_00856888[i];
		return g_00856878[i];
	}
	return g_00856880[i];
}

// HYPOTHESIS: whether the roll is the damage byte of the range's band; false beyond the last band.
// FUNCTION: STARFLEETOP 0x004e12f6
bool fn_004e12f6(float range, int param_2)
{
	int i = 0;
	while (range >= ((const float *)g_00856890)[i])
	{
		if (++i >= 7)
			return false;
	}
	return param_2 == g_00856888[i];
}

// FUNCTION: STARFLEETOP 0x004e1359
// FUNCTION: STARFLEETOP 0x004e134d
// FUNCTION: STARFLEETOP 0x004e1343
tStandard_Hellbore_Creator g_Standard_Hellbore_Creator;
