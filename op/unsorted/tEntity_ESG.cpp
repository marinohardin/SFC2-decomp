#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tNetMsg_kKillEntity.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the stream archive helpers; see Source/entity/entity_physical.cpp.
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041dbc5
tEntity_ESG::tEntity_ESG()
{
	fClassification |= 0x40;
	fProperties |= 5;
	field_0x254 = 0;
	field_0x258 = 0;
}

// FUNCTION: STARFLEETOP 0x0041dbed
void tEntity_ESG::vfunction26(short a1, int a2, int a3, int a4, int a5)
{
}

// FUNCTION: STARFLEETOP 0x0041dbf0
int tEntity_ESG::vfunction18()
{
	return 0xb;
}

// FUNCTION: STARFLEETOP 0x0041dc7c
void tEntity_ESG::vfunction5()
{
	if (fIsAlive)
	{
		vfunction72();
		fIsAlive = 0;
		if (g_008e1060.fn_004235fa(fID))
		{
			tNetMsg_kKillEntity msg;
			msg.field_0x4 = true;
			gNetControl.mQueueMsg(&msg, tNetMsg::kKillEntity, fID, 0.0);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0041dd82
void tEntity_ESG::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity ESG:", s, mode);
	fn_0040e689(s);
	fn_0040e691(s);
}

// HYPOTHESIS: the mode byte at +0x1c0 selects a kind 0 to 3 for slot 14 of the object at
// 0x0084b47c, whose int result goes to +0x254. The header has no member at +0x1c0 and no slot 14
// yet (HEADER REQUEST filed), so this body is incomplete and slot 13 stands in.
// FUNCTION: STARFLEETOP 0x0041ddbd
void tEntity_ESG::vfunction71()
{
	char mode = ((char *)this)[0x1c0];
	if (mode == 1)
		g_0084b47c->vfunction14(0, field_0x1c4);
	else if (mode == 2)
		g_0084b47c->vfunction14(1, field_0x1c4);
	else if (mode == 4)
		g_0084b47c->vfunction14(2, field_0x1c4);
	else if (mode == 0)
		g_0084b47c->vfunction14(3, field_0x1c4);
}

// FUNCTION: STARFLEETOP 0x0042167b
int tEntity_ESG::vfunction21()
{
	return 1;
}
