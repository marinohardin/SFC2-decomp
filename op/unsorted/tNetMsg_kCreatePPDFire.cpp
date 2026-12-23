#include <stdlib.h>
#include "unsorted/tPPD.h"
#include "unsorted/tNetMsg_kCreatePPDFire.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern double g_0090bef0;

// HYPOTHESIS: sends the create message for each of the four running pulses whose time has come and
// sets the time of its next one, 1/32 later. The count in field_471 is negative until the first
// pulse is sent; the amount is marked with 1000 for the first pulse and 2000 for the last.
// The symbol table lists it under the message's destructor, but it only has a local of that type.
// FUNCTION: STARFLEETOP 0x004eb095
void tPPD::fn_004eb095()
{
	for (int i = 0; i < 4; i++)
	{
		if (field_471[i] != 0 && g_0090bef0 > field_478[i])
		{
			int value = fn_004eaca8(i);
			if (field_471[i] < 0)
				value += 1000;
			else if (field_471[i] == 1)
				value += 2000;
			field_471[i] = abs(field_471[i]) - 1;
			field_478[i] += 0.03125;
			// The original looks the current target up and does not use the result.
			g_008e1060.fn_0042496f(fTarget);
			if (fn_004ea712((tPhysicalEntity *)g_008e1060.fn_004249d3(targets.field_4ac[i])))
			{
				tNetMsg_kCreatePPDFire msg;
				msg.field_0x4 = targets.field_4ac[i];
				msg.field_0x8 = g_008e1060.mGetNextPlayerID();
				msg.field_0xd = field_c4;
				msg.field_0xc = fWeaponType;
				msg.field_0xe = field_fc;
				msg.field_0x10 = value;
				msg.field_0x14 = vfunction140();
				gNetControl.mQueueMsg(&msg, 7, vfunction37(), 0.0);
			}
			if (field_471[i] == 0)
			{
				field_478[i] = 0.0;
				flags.field_498[i] = 0;
				values.field_49c[i] = 0;
			}
		}
	}
}
