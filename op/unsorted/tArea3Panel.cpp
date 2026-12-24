//	tArea3Panel.cpp: tArea3Panel, the base class of the fleet panel.
// Evidence:  the analysis's class names for the panel's functions (original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0043c6a2_owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tCommunicationsPanel.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tHelmOfficerSystem.h"

long fn_004d33a8( long arg1, long arg2 );

extern tEntityMgr g_008e1060;
// HYPOTHESIS: the states of the communications panel's four buttons; four variables, since the
// compiler reads two elements of one array together.
extern bool g_0084c5b8;
extern bool g_0084c5b9;
extern bool g_0084c5ba;
extern bool g_0084c5bb;
// HYPOTHESIS: the names of the panel's pages, indexed by the communications officer's field_184.
extern const char *g_0084c5bc[];

// FUNCTION: STARFLEETOP 0x0048a74a
void tArea3Panel::vfunction2()
{
	fn_004d3331(m_psz04);
}

// Handles a click on one of the helm's controls; the argument points at the control's id.
// MATCH-ONLY: the casts to tObject_00525081 and fn_0043c6a2_owner; the classes used here have no
// declaration of 0x00525081 and 0x0043c6a2.
// FUNCTION: STARFLEETOP 0x0048a9c1
void tArea3Panel::vfunction3(int *param_1)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (!ship)
		return;
	switch (*param_1)
	{
	case 0x1003e:
		ship->field_ad4->vfunction79()->fn_0043c6d6();
		break;
	case 0x10044:
		{
			ship->field_ad4->vfunction79()->fn_0043c6cb();
			c_0046aa10_message msg;
			msg.id = 0x10043;
			fn_0046aa2b(&msg);
		}
		break;
	case 0x10045:
		{
			ship->field_ad4->vfunction79()->fn_0043c6aa();
			c_0046aa10_message msg;
			msg.id = 0x10043;
			fn_0046aa2b(&msg);
		}
		break;
	case 0x10046:
		{
			((fn_0043c6a2_owner *)ship->field_ad4->vfunction79())->fn_0043c6a2();
			c_0046aa10_message msg;
			msg.id = 0x10043;
			fn_0046aa2b(&msg);
		}
		break;
	case 0x10047:
		{
			ship->field_ad4->vfunction79()->fn_0043c6b5();
			c_0046aa10_message msg;
			msg.id = 0x10043;
			fn_0046aa2b(&msg);
		}
		break;
	case 0x10048:
		{
			ship->field_ad4->vfunction79()->fn_0043c6c0();
			c_0046aa10_message msg;
			msg.id = 0x10043;
			fn_0046aa2b(&msg);
		}
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0048ab3a
tCommunicationsPanel::tCommunicationsPanel()
{
	field_8 = 0;
	int page = 0;
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tCommunicationsOfficerSystem *officer = ship->field_ad4->vfunction80();
		if (officer)
		{
			page = officer->field_184;
			officer->fn_0043b1eb(g_0084c5b8, g_0084c5b9, g_0084c5ba, g_0084c5bb);
		}
	}
	m_psz04 = g_0084c5bc[page];
	fn_004d3331(m_psz04);
	fn_004d3331("CommButtons");
	fn_004d33a8(0x10081, g_0084c5b8 ? 1 : 0);
	fn_004d33a8(0x10082, g_0084c5b9 ? 1 : 0);
	fn_004d33a8(0x10083, g_0084c5ba ? 1 : 0);
	fn_004d33a8(0x10084, g_0084c5bb ? 1 : 0);
	field_10 = 0;
}
