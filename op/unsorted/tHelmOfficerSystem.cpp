// Unit:      unsorted/tHelmOfficerSystem.cpp
// Functions: 0x0043b959 to 0x0043c076, 18 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define FN_OWNER_SLOT79_RESULT_FIELDS	// MATCH-ONLY
// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/fn_00510a85_object.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079b098[];
// HYPOTHESIS: an interval; 0x0043bdb6 takes half of it off the times it sets.
extern float g_0090bedc;

// The class is in unsorted/tHelmOfficerSystem.h; empty lines keep the line numbers.
#include "unsorted/tHelmOfficerSystem.h"






















































// FUNCTION: STARFLEETOP 0x0043b959
tHelmOfficerSystem::tHelmOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag)
	: tOfficerSystem(pOwner, pGroup, pEntry, nFlag)
{
	(&field_100)->vfunction5(0.0f);
	(&field_100)->vfunction4(1.0f);
	(&field_100)->vfunction3(0.0f);
	// HYPOTHESIS: dispatched through the vftable, as in tShieldSystem's constructor.
	tIndividualShipSystem *system = this;
	system->vfunction49(0x80 - field_14);
	system->vfunction47(0x80 - field_10);
	field_bc = 0.6666f;
	field_c0 = 0.3333f;
	((fn_004c45e5_value *)&field_124)->vfunction2(0.0f);
	field_d0 = 0.0f;
	field_ec = 0;
	field_ed = 0;
	field_c8 = 0;
	field_e0 = 0.0f;
	field_b1 = 0;
	field_b0 = 0;
	field_e4 = 0.0f;
	field_b8 = 0;
	field_f8 = 1;
	field_e8 = 0.0f;
	field_c4 = 0.0f;
	switch (field_80)
	{
	case 4:
	case 5:
		field_c4 = 0.166666f;
		break;
	case 1:
		field_c4 = -0.166666f;
		break;
	}
	field_fc = -1;
	field_144 = 0;
	field_cc = 0.0f;
	field_b2 = 0;
	field_b4 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x0043bad6
void tHelmOfficerSystem::vfunction100(long param_1)
{
	field_80 = param_1;
	if (param_1 == 5)
		field_b8++;
}

// FUNCTION: STARFLEETOP 0x0043baee ??_GtHelmOfficerSystem@@UAEPAXI@Z

// The destructor is implicit: it stores no vftable of its own class.
// FUNCTION: STARFLEETOP 0x0043bb0a ??1tHelmOfficerSystem@@UAE@XZ

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_0043bb7d_owner.h"








// FUNCTION: STARFLEETOP 0x0043bb7d
void fn_0043bb7d_owner::fn_0043bb7d(int a1)
{
	m_140 = a1;
}

// The class is in the header below; empty lines keep the line numbers.
#include "unsorted/fn_0043bb8a_owner.h"








// FUNCTION: STARFLEETOP 0x0043bb8a
int fn_0043bb8a_owner::fn_0043bb8a()
{
	return m_140;
}

// FUNCTION: STARFLEETOP 0x0043bb91
void tHelmOfficerSystem::fn_0043bb91(int param_1)
{
	field_bc = param_1 >= 1 ? (param_1 - 1) * 0.16666667f : 0.0f;
}

// FUNCTION: STARFLEETOP 0x0043bbb7
void tHelmOfficerSystem::vfunction39(float param_1)
{
	tRepairableShipSystem::vfunction39(param_1);

	if (field_c0 != 0.3333f)
	{
		field_c0 += param_1 * 0.025f;
		if (field_c0 > 0.3333f)
			field_c0 = 0.3333f;
	}

	if (field_b1)
	{
		tEntityShip *ship = (tEntityShip *)vfunction33();
		if (ship)
		{
			if (ship->vfunction59() >= 0)
			{
				tID id = ship->fID;
				if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
					g_0096908c->vfunction5("WeaselWarning", 2, (long)g_0079b098, 0.25f);
				ship->vfunction61();
			}
			tSensorGroupSystem *sensors = ship->field_ad4->vfunction84();
			// HYPOTHESIS: a flag byte at +0x1d8, which the class's header leaves in its padding.
			if (sensors->pad1a4[0x1d8 - 0x1a4])
			{
				g_0096908c->vfunction5("ErraticMissiles", 1, (long)g_0079b098, 0.25f);
				sensors->fn_0043e09e();
			}
		}
	}

	if (field_fc != -1 && field_ed)
	{
		int heading;
		switch (field_fc)
		{
		case 0:
			heading = (tAngle)(((tEntityShip *)vfunction33())->field_0x90 - 0x800) & 0x1fff;
			break;
		case 1:
			heading = (tAngle)(((tEntityShip *)vfunction33())->field_0x90 + 0x800) & 0x1fff;
			break;
		case 2:
			heading = (tAngle)(((tEntityShip *)vfunction33())->field_0x90 + 0xc00) & 0x1fff;
			break;
		case 3:
			heading = (tAngle)(((tEntityShip *)vfunction33())->field_0x90 - 0xc00) & 0x1fff;
			break;
		case 4:
			heading = (tAngle)(((tEntityShip *)vfunction33())->field_0x90 - 0x1000) & 0x1fff;
			break;
		default:
			heading = (tAngle)(((tEntityShip *)vfunction33())->field_0x90 - 0x1000) & 0x1fff;
			break;
		}
		tNetMsg_kMoveInDirection msg;
		msg.field_0x4 = heading;
		msg.field_0x6 = 0;
		((tEntityShip *)vfunction33())->fn_00414bfa(&msg);
		field_fc = -1;
	}

	if (field_b2)
	{
		field_b4 -= param_1;
		if (field_b4 <= 0.0f)
		{
			field_b2 = 0;
			field_b4 = 0.0f;
		}
	}
}

// HYPOTHESIS: starts the manoeuvre field_ec stands for, or calls it off when it is already
// under way; param_1 starts it with no charge to wait for.
// FUNCTION: STARFLEETOP 0x0043bdb6
void tHelmOfficerSystem::fn_0043bdb6(bool param_1)
{
	static tObject_0040ce21 marker("Bootlegger!");

	tEntityShip *ship = (tEntityShip *)vfunction33();
	if (!field_ed && !((tShipSystems *)ship->field_ad4)->vfunction44())
	{
		if (field_ec)
		{
			if (field_c8 != true)
			{
				field_ec = 0;
				field_d0 = 0.0f;
				field_e4 = 0.0f;
				tMinMaxFloat *value = &field_100;
				value->vfunction3(0.0f);
				fn_0043c6d6();
			}
		}
		else
		{
			field_ec = 1;
			field_e8 = 0.0f;
			field_e0 = 0.0f;
			field_e4 = 0.2f;
			field_d8 = field_e4 - g_0090bedc * 0.5f;
			if (vfunction35())
				g_p0096d5d8->fn_00510a85(16);
			if (param_1)
			{
				field_d0 = 0.0f;
				field_d4 = 0.0f;
			}
			else
			{
				field_d0 = fn_0043c50f();
				field_d4 = field_d0 - g_0090bedc * 0.5f;
			}
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0043beec _$E15

// MATCH-ONLY: 0x0043beed reads its four factors from constants of its own (0x0079bc2c to 0x0079bc38),
// not from the pooled ones; the 6.0 of 0x0043bf5e is the pooled one at 0x00797298.
static const float k_0079bc2c = 6.0f, k_0079bc30 = 5.5f, k_0079bc34 = 4.5f, k_0079bc38 = 4.0f;
// FUNCTION: STARFLEETOP 0x0043beed
float tHelmOfficerSystem::fn_0043beed()
{
	tEntityShip *ship = (tEntityShip *)vfunction33();
	float speed = 0.0f;
	if (ship)
	{
		speed = ship->vfunction55();
		if (speed == 0.0f)
			speed = 1.0f;
	}

	float factor = 5.0f;
	switch (field_80)
	{
	case 5:
		factor = k_0079bc38;
		break;
	case 4:
		factor = k_0079bc34;
		break;
	// MATCH-ONLY: 0x0043beed tests rank 3 on its own; an empty case is merged with the default.
	case 3:
		factor *= 1.0f;
		break;
	case 2:
		factor = k_0079bc30;
		break;
	case 1:
		factor = k_0079bc2c;
		break;
	}
	return factor * speed;
}

// FUNCTION: STARFLEETOP 0x0043bf5e
float tHelmOfficerSystem::fn_0043bf5e()
{
	tEntityShip *ship = (tEntityShip *)vfunction33();
	float speed = 0.0f;
	if (ship)
	{
		speed = ship->vfunction55();
		if (speed == 0.0f)
			speed = 1.0f;
	}

	float factor = 6.0f;
	switch (field_80)
	{
	case 5:
		factor = 3.0f;
		break;
	case 4:
		factor = 4.8f;
		break;
	case 1:
		factor = 6.6000004f;
		break;
	}
	return factor * speed;
}

// FUNCTION: STARFLEETOP 0x0043bfc1
int tHelmOfficerSystem::fn_0043bfc1()
{
	return field_ec || field_ed;
}

// FUNCTION: STARFLEETOP 0x0043bfd7
void tHelmOfficerSystem::fn_0043bfd7()
{
	field_b1 = 1;
	if (vfunction35())
		g_p0096d5d8->fn_00510a85(13);
}

// FUNCTION: STARFLEETOP 0x0043bff8
void tHelmOfficerSystem::fn_0043bff8()
{
	field_b1 = 0;
	field_b2 = 1;
	field_3c = 0.0f;
	field_40 = 0.0f;
	field_b4 = 1.0f;
}

// FUNCTION: STARFLEETOP 0x0043c019
char fn_owner_slot79_result::fn_0043c019()
{
	return field_b1;
}

// FUNCTION: STARFLEETOP 0x0043c020
void tHelmOfficerSystem::fn_0043c020()
{
	field_3c = 0.0f;
	if (field_ec)
		field_3c = fn_0043beed();
	if (field_b1)
		field_3c += fn_0043bf5e();
	field_40 = field_3c;
}

// FUNCTION: STARFLEETOP 0x0043c057
float tHelmOfficerSystem::vfunction72()
{
	if (field_40 <= 0.0f)
		fn_0043c020();
	return tIndividualShipSystem::vfunction72();
}

// HYPOTHESIS: takes what the manoeuvre under way costs out of an amount, and returns the rest.
// FUNCTION: STARFLEETOP 0x0043c076
float tHelmOfficerSystem::vfunction76(float param_1, float param_2)
{
	if (field_ec || field_ed || field_b1)
	{
		if (field_3c <= 0.0f)
			fn_0043c020();
		if (param_1 < field_3c && field_ec)
		{
			field_ec = 0;
			field_3c = 0.0f;
			return param_1;
		}
		if (param_1 < field_3c && field_ed)
			return 0.0f;
		param_1 -= field_3c;
	}
	return param_1;
}
