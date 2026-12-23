#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntity_Seeker.h"

extern tEntityMgr g_008e1060;
// HYPOTHESIS: two int globals the seeker picks between; read only here so far.
extern int g_0085600c;
extern int g_00856010;

// The class is in unsorted/tNetMsg_kCreateSeekerAtPoint.h; empty lines keep the line numbers.
#include "unsorted/tNetMsg_kCreateSeekerAtPoint.h"















// HYPOTHESIS: tells every machine to create this seeker at its point, sent six times
// 150 apart.
// FUNCTION: STARFLEETOP 0x0041eeaf
void tEntity_Seeker::fn_0041eeaf()
{
	if (g_008e1060.fn_0042496f(field_0x1c4)) {
		tNetMsg_kCreateSeekerAtPoint msg;
		msg.fField04 = fTargetID;
		msg.fField0d = 0;
		msg.fField0c = '%';
		fn_0041ee42(&msg.fField0c, &msg.fField0d, &msg.fField14);
		msg.fField0d = 0;
		msg.fField10 = 0xc;
		msg.fPoint = fCurrPos;
		if (msg.fField0c == '/')
			msg.fField0c = '%';
		for (int i = 0; i < 900; i += 150) {
			msg.fField08 = g_008e1060.mGetNextPlayerID();
			gNetControl.mQueueMsg(&msg, 0xc, field_0x1c4, i);
		}
	}
}

// HYPOTHESIS: a helper the original inlined (it has no address of its own): the value is
// computed before the message's other fields are filled and stored after them, which a
// switch written in the function itself does not give.
inline int fn_0041ef62_value(unsigned char kind)
{
	switch (kind) {
	case 1:
		return g_00856010 / 6;
	case 0:
		return g_0085600c / 6;
	default:
		return g_0085600c / 6;
	}
}

// HYPOTHESIS: reports event 8 for this seeker, then sends the create message six times
// 150 apart, with a sixth of one of two globals in +0x10 chosen by the seeker's kind.
// FUNCTION: STARFLEETOP 0x0041ef62
void tEntity_Seeker::fn_0041ef62()
{
	tNetMsg_kCreateSeekerAtPoint msg;
	g_0084b47c->vfunction7(8, fID);
	fn_0041ee42(&msg.fField0c, &msg.fField0d, &msg.fField14);
	int value = fn_0041ef62_value(msg.fField0c);
	msg.fField0c = '0';
	msg.fField0d = 2;
	msg.fField04 = fTargetID;
	msg.fPoint = fCurrPos;
	msg.fField10 = value;
	for (int i = 0; i < 900; i += 150) {
		msg.fField08 = g_008e1060.mGetNextPlayerID();
		gNetControl.mQueueMsg(&msg, 0xc, field_0x1c4, i);
	}
}
