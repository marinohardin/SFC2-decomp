//	tArea3Panel.cpp: tArea3Panel, the base class of the fleet panel.
// Evidence:  the analysis's class names for the panel's functions (original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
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
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tShipSystems.h"

class fn_004d3609_record;
class fn_004d3ef7_object;

fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d3609( fn_004d3609_record* arg1, long arg2, long arg3 );
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

extern tEntityMgr g_008e1060;
// HYPOTHESIS: the states of the communications panel's four buttons; four variables, since the
// compiler reads two elements of one array together.
extern bool g_0084c5b8;
extern bool g_0084c5b9;
extern bool g_0084c5ba;
extern bool g_0084c5bb;
// HYPOTHESIS: the names of the panel's pages, indexed by the communications officer's field_184.
extern const char *g_0084c5bc[];
// The names of the 25 weapon buttons ("Weapon1" first), of the four other system buttons
// ("Sensors" first) and of the system types ("PHOTON" first).
extern const char *g_0084fdcc[25];
extern const char *g_0084fe78[4];
extern const char *g_0084fe98[];

// HYPOTHESIS: a global matrix at 0x00916ef8; its name is not known.
// FUNCTION: STARFLEETOP 0x0048a701
// FUNCTION: STARFLEETOP 0x0048a712
tMatrix g_00916ef8;

// HYPOTHESIS: the player's entity is kept at +0x0c, which tArea3Panel does not declare: the
// derived panels declare their own members from +0x08.
// FUNCTION: STARFLEETOP 0x0048a724
tArea3Panel::tArea3Panel()
{
	*(tObject_00423831_entity **)((char *)this + 0xc) =
		g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
}

// FUNCTION: STARFLEETOP 0x0048a74a
void tArea3Panel::vfunction2()
{
	fn_004d3331(m_psz04);
}

// Makes a ship's hull and its group of system buttons under a parent, and ties each button to
// the ship's system. Returns the group.
// FUNCTION: STARFLEETOP 0x0048a77a
tVisGroup *tArea3Panel::fn_0048a77a(tObject_0042496f *pShip, int param_2, char *pszName, char *pszForm, tVisObject *pParent)
{
	tVarButtonGroup *group = 0;
	if (pShip)
	{
		if (pShip->field_0x870 >= 0 && pShip->field_0x870 <= 24)
		{
			// HYPOTHESIS: the ship's record at +0x1c0, which 0x004d3609 makes the names from.
			fn_004d3609((fn_004d3609_record *)((char *)pShip + 0x1c0), (long)"VERTICALS_", (long)pszName);
			fn_004d3609((fn_004d3609_record *)((char *)pShip + 0x1c0), (long)"SYSTEMS_", (long)pszForm);
		}
		tVisObject *hull = (tVisObject *)fn_004d3232((long)pszName, (long)"A3_TEMPLATE", (long)pParent, 0, 0);
		group = dynamic_cast<tVarButtonGroup *>((tVisObject *)
			fn_004d3232((long)pszForm, (long)"A3_TEMPLATE", (long)hull, 0, 0));
		if (hull && pParent)
			hull->vfunction7(pParent->field_3C.x, pParent->field_3C.y);
		if (group)
		{
			if (gObject_0092deb4->vfunction39() == 3)
				hull->fn_0067cd70(-7, 0);
			for (int i = 0; i < 25; i++)
			{
				tIndividualShipSystem *system = (tIndividualShipSystem *)((tShipSystems *)pShip->field_0xad4)->vfunction148(i + 0x31);
				if (system)
				{
					tSystemButton *button = (tSystemButton *)group->fn_004bec6b(g_0084fdcc[i]);
					if (button)
					{
						int type = system->vfunction13();
						button->vfunction48((int)g_0084fe98[type]);
						button->vfunction51(system);
						if (param_2 != 1)
							button->vfunction49(false);
						else
							button->vfunction49(true);
						button->fn_004d4f20(param_2);
					}
				}
			}
			for (int j = 0; j < 4; j++)
			{
				tSystemButton *button = (tSystemButton *)group->fn_004bec6b(g_0084fe78[j]);
				if (button)
				{
					tIndividualShipSystem *system;
					switch (j)
					{
					case 3:
						system = (tIndividualShipSystem *)((tShipSystems *)pShip->field_0xad4)->vfunction89();
						break;
					case 2:
						system = (tIndividualShipSystem *)((tShipSystems *)pShip->field_0xad4)->vfunction76();
						break;
					case 1:
						system = (tIndividualShipSystem *)((tShipSystems *)pShip->field_0xad4)->vfunction88();
						break;
					case 0:
						system = (tIndividualShipSystem *)((tShipSystems *)pShip->field_0xad4)->vfunction85();
						break;
					}
					if (system)
					{
						int type = system->vfunction13();
						button->vfunction48((int)g_0084fe98[type]);
						button->vfunction51(system);
						button->fn_004d4f20(param_2);
						button->vfunction49(false);
					}
				}
			}
		}
	}
	else
	{
		strcpy(pszName, "NoTgtHull");
		strcpy(pszForm, "NoTgtSys");
	}
	return (tVisGroup *)group;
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
			officer->dc_SetMessageFilter(g_0084c5b8, g_0084c5b9, g_0084c5ba, g_0084c5bb);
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
