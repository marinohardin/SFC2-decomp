#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDisruptorTube.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
// The original loads these two from memory: 1.0f and 2.0f.
extern const float g_007a679c;
extern const float g_007a67a0;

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

// FUNCTION: STARFLEETOP 0x004da7cf
// FUNCTION: STARFLEETOP 0x004da7c5
tDisruptor1_Creator g_Disruptor1_Creator;
