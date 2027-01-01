#include "unsorted/tWeaponMgr__tWeaponCreator.h"

#include "unsorted/tTRBeam.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;
extern double g_00799f68;

// HYPOTHESIS: sends the create message for the beam's shot to its target, delayed by the
// frame time plus three times the argument.
// FUNCTION: STARFLEETOP 0x004eb7f9
void tTRBeam::fn_004eb7f9(float param_1)
{
	int value = fn_004eb5a7();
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

// HYPOTHESIS: fires the beam, up to five times when the argument is set, and returns 0 when a shot
// has fired, otherwise a reason code, as tESGLance's 0x004de0fe does.
// FUNCTION: STARFLEETOP 0x004eb8c2
int tTRBeam::vfunction136(char param_1)
{
	if (!vfunction134())
		return 0x20;
	bool fired = false;
	int result;
	int count = 0;
	while ((result = fn_004d87e3(0)) == 0x200)
	{
		if (!(field_3c >= field_38 && vfunction106() > 0))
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
		fn_004eb7f9(fn_004d786e());
		fired = true;
		vfunction103();
		vfunction65(field_fc);
		vfunction147();
		count++;
		if (!param_1 || count >= 5)
			break;
	}
	if (fired)
		return 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x004eb9f0
// FUNCTION: STARFLEETOP 0x004eb9e4
// FUNCTION: STARFLEETOP 0x004eb9da
tTRBeamLight_Creator g_0092f220;
