#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tHeavyPhotonTube.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
// The original loads the damage to the firing ship from memory.
extern float g_007a77dc;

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

// FUNCTION: STARFLEETOP 0x004e08d8
// FUNCTION: STARFLEETOP 0x004e08ce
tHeavy_Photon_Creator g_Heavy_Photon_Creator;
