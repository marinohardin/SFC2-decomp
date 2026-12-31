#include "unsorted/tWeaponMgr__tWeaponCreator.h"

#include "unsorted/tPhaserB.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;
extern double g_00799f68;

// HYPOTHESIS: sends the create message for the phaser's shot to its target, delayed by the
// frame time plus three times the argument.
// FUNCTION: STARFLEETOP 0x004e5022
void tPhaserB::fn_004e5022(float param_1)
{
	int value = fn_004e4e50();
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

// HYPOTHESIS: fires the next ready bank, or with param_1 set up to five in a row; returns 0
// once a bank has fired, otherwise a reason code, as tPhaserBank's 0x004e28fc.
// FUNCTION: STARFLEETOP 0x004e50eb
int tPhaserB::vfunction136(char param_1)
{
	int result;
	if (!vfunction134())
		result = 0x20;
	else
	{
		bool fired = false;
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
			float angle = fn_004d786e();
			vfunction103();
			fn_004e5022(angle);
			fired = true;
			vfunction65(field_fc);
			vfunction147();
			++count;
			if (!param_1 || count >= 5)
				break;
		}
		if (fired)
			result = 0;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004e522e
// FUNCTION: STARFLEETOP 0x004e5222
// FUNCTION: STARFLEETOP 0x004e5218
tPhaserB_Creator g_0092efb0;
