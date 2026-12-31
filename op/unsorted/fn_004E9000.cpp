#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tPlasmaLauncher.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: sends the create message of a torpedo of the launcher's own type with no damage,
// delayed as in 0x004e8c69. The symbol table lists it under the message's destructor, but it only
// has a local of that type.
// FUNCTION: STARFLEETOP 0x004e917f
void tPlasmaLauncher::fn_004e917f(float param_1)
{
	tNetMsg_kCreateSeeker msg;
	msg.field_04 = fTarget;
	msg.field_08 = g_008e1060.mGetNextPlayerID();
	msg.field_0d = field_c4;
	msg.field_0c = fWeaponType;
	msg.field_0e = field_fc;
	msg.field_10 = 0;
	msg.field_12 = vfunction140();
	int32u roll = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
	double delay = roll * 50 + param_1 * 4.444f;
	gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), delay);
}

// FUNCTION: STARFLEETOP 0x004e9263
// FUNCTION: STARFLEETOP 0x004e9257
// FUNCTION: STARFLEETOP 0x004e924d
tPlasmaR_Creator g_0092f0f0;
