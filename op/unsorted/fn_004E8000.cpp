#include "unsorted/tPlasmaLauncher.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
// The damage of a torpedo by type, as in tPlasmaLauncher's slot 114.
extern signed char g_007a8cb4[];

// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: sends the create message of a torpedo, delayed by the angle 0x004d786e gives
// (param_1) and a roll of one to six. A launch from nearer than 10 also damages the firing ship.
// The symbol table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004e8c69
void tPlasmaLauncher::fn_004e8c69(float param_1, int param_2)
{
	int damage = g_007a8cb4[fProjectileType];
	int mode = (unsigned char)field_fc;
	if (fProjectileType == 4)
		mode = 0;
	if (mode == 8)
		damage *= 2;
	if (g_0092eabd)
	{
		tEntity *ship = (tEntity *)vfunction33();
		int shipID = -1;
		if (ship)
			shipID = ship->fID;
		// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
		fn_004d8916(shipID, fTarget, 0.0f, damage, (int)"PlasmaLauncher");
	}
	tNetMsg_kCreateSeeker msg;
	msg.field_04 = param_2;
	msg.field_08 = g_008e1060.mGetNextPlayerID();
	msg.field_0d = field_c4;
	switch (fProjectileType)
	{
	case 0:
		msg.field_0c = 0;
		break;
	case 1:
		msg.field_0c = 1;
		break;
	case 2:
		msg.field_0c = 2;
		break;
	case 3:
		msg.field_0c = 3;
		break;
	case 4:
		msg.field_0c = 4;
		break;
	case 5:
		msg.field_0c = 5;
		break;
	case 6:
		msg.field_0c = 6;
		break;
	case 7:
		msg.field_0c = 7;
		break;
	}
	msg.field_0e = mode;
	msg.field_10 = damage;
	msg.field_12 = vfunction140();
	if (msg.field_0c == 7)
		msg.field_12 = 15;
	// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
	int32u roll = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
	double delay = roll * 50 + param_1 * 4.444f;
	gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), delay);
	float distance = g_008e1060.mGetDistanceFromEntities((tEntity *)vfunction33(), vfunction34());
	if (distance < 10.0f && damage > 0)
	{
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		((tPhysicalEntity *)vfunction33())->vfunction27(vfunction37(), field_c8, damage * 0.25, seed, 0);
	}
}

// HYPOTHESIS: launches several type 3 torpedoes at once, the number by the type loaded, one at each
// target in field_474. The report reads the entry after the one the message carries. The symbol
// table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004e8e88
void tPlasmaLauncher::fn_004e8e88(float param_1)
{
	int count;
	switch (fProjectileType)
	{
	case 0:
		count = 5;
		break;
	case 1:
		count = 3;
		break;
	case 2:
		count = 2;
		break;
	default:
		count = 1;
		break;
	}
	int damage = g_007a8cb4[3];
	fn_004e8fe4(count);
	do
	{
		if (field_474[count - 1] != -1)
		{
			if (g_0092eabd)
			{
				tEntity *ship = (tEntity *)vfunction33();
				int shipID = -1;
				if (ship)
					shipID = ship->fID;
				// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
				fn_004d8916(shipID, field_474[count], 0.0f, damage, (int)"PlasmaLauncher");
			}
			tNetMsg_kCreateSeeker msg;
			msg.field_04 = field_474[count - 1];
			msg.field_08 = g_008e1060.mGetNextPlayerID();
			msg.field_0d = field_c4;
			msg.field_0c = 3;
			msg.field_0e = field_fc;
			msg.field_10 = damage;
			msg.field_12 = vfunction140();
			int32u roll = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
			double delay = roll * 50 + param_1 * 4.444f;
			gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), delay);
		}
		count--;
	} while (count > 0);
}
