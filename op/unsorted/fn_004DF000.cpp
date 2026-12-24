#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tFusionCannon.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
extern double g_00799f68;
extern const float g_0085653c;
// The exe's 89.9f constant (0x42b3cccc), one ulp below what a literal gives.
extern const float g_007a7530;

// HYPOTHESIS: sends the create message of a shot, delayed by the frame time and the angle
// 0x004d786e gives (param_1). A weapon of type 0x13 fired in mode 7 also takes 0x80 off its own
// level and damages the firing ship by one. The symbol table lists it under the message's
// destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004df0c2
void tFusionCannon::fn_004df0c2(float param_1)
{
	int damage = fn_004def3d();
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
	gNetControl.mQueueMsg(&msg, 6, vfunction37(), param_1 * 4.444f + (frame + 1) * 50);
	if (field_fc == 7 && fWeaponType == 0x13)
	{
		field_10 -= 0x80;
		if (field_10 < 0)
			field_10 = 0;
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		((tPhysicalEntity *)vfunction33())->vfunction27(vfunction37(), field_c8, 1, seed, 1);
	}
}

// FUNCTION: STARFLEETOP 0x004df200
int tFusionCannon::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	// HYPOTHESIS: an early return beside a result variable; the form closest to the exe's layout.
	int result = 0;
	if (field_fc == 1)
	{
		if (field_f4 > g_007a7530)
			return 1;
	}
	else if (field_f4 > 249.9f)
		result = 1;
	else if (fWeaponType == 20)
	{
		if (field_f4 >= g_0085653c)
			result = 1;
	}
	return result;
}

extern float g_007962f8;	// 10.0f

// The four damage tables and the six ranges their columns start from, as tFusionCannon's other
// slots use them, and one more range entry of 8.0f.
extern unsigned char g_008564a4[][6];
extern unsigned char g_008564c8[][6];
extern unsigned char g_008564ec[][6];
extern unsigned char g_00856510[][6];
extern unsigned char g_00856534[];
extern unsigned char g_007a72c0[];

// FUNCTION: STARFLEETOP 0x004df26c
int tFusionCannon::fn_004df26c(int step, float range)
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
	while (range >= ((const float *)g_00856534)[column])
	{
		column++;
		if (column >= 6)
			return 0;
	}
	int damage = 0;
	while (step > 6)
	{
		step--;
		column++;
		if (column >= 6)
			return 0;
	}
	int row = step - 1;
	if (fWeaponType == 0x13)
	{
		switch ((unsigned char)field_fc)
		{
		case 0:
			damage = g_008564a4[0][row * 6 + column];
			break;
		case 1:
			if (range <= *(const float *)g_007a72c0 * g_007962f8)
				damage = g_008564c8[0][row * 6 + column];
			else
				damage = 0;
			break;
		case 7:
			if (range <= *(const float *)g_007a72c0 * g_007962f8)
				damage = g_008564ec[0][row * 6 + column];
			else
				damage = 0;
			break;
		}
	}
	else
		damage = g_00856510[0][row * 6 + column];
	return damage;
}

// FUNCTION: STARFLEETOP 0x004df37b
bool tFusionCannon::vfunction134()
{
	if (field_3c < field_38 && fSecondCharge < field_38 && fThirdCharge < field_38 && fFourthCharge < field_38)
		return false;
	return vfunction106() > 0 && vfunction64();
}

// FUNCTION: STARFLEETOP 0x004df3f0
// FUNCTION: STARFLEETOP 0x004df3e6
tStandard_Fusion_Creator g_Standard_Fusion_Creator;
