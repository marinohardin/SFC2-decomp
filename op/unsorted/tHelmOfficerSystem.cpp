// Unit:      unsorted/tHelmOfficerSystem.cpp
// Functions: 0x0043b959 to 0x0043c076, 18 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tNetMsg_kMoveInDirection.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079b098[];

// HYPOTHESIS: only the members the functions here touch; names and types are unknown. The three
// functions with no vftable reference are taken to be members because they lie among this
// class's functions and use its offsets.
class tHelmOfficerSystem : public tOfficerSystem
{
public:
	tHelmOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag);
	virtual void vfunction39(float param_1);
	virtual void vfunction100(long param_1);
	void fn_0043bb91(int param_1);
	int fn_0043bfc1();
	void fn_0043bff8();
	void fn_0043c020();
	virtual float vfunction72();

	char field_b0;
	char field_b1;
	char field_b2;
	char pad_b3;
	float field_b4;
	char field_b8;
	char pad_b9[3];
	float field_bc;
	// HYPOTHESIS: a level 0x0043bbb7 raises with time, up to 0.3333.
	float field_c0;
	// HYPOTHESIS: the captain's rank raises or lowers it by a sixth.
	float field_c4;
	char field_c8;
	char pad_c9[3];
	float field_cc;
	float field_d0;
	char pad_d4[0xe0 - 0xd4];
	float field_e0;
	float field_e4;
	float field_e8;
	char field_ec;
	char field_ed;
	char pad_ee[0xf8 - 0xee];
	char field_f8;
	char pad_f9[3];
	// HYPOTHESIS: a pending turn, 0 to 4, or -1 for none; 0x0043bbb7 sends it as a heading.
	int field_fc;
	tMinMaxFloat field_100;
	tValue<float> field_124;
	int field_140;
	int field_144;
};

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043bb7d_owner
{
public:
	void fn_0043bb7d(int a1);

	char	pad00[0x140];
	int	m_140;
};

// FUNCTION: STARFLEETOP 0x0043bb7d
void fn_0043bb7d_owner::fn_0043bb7d(int a1)
{
	m_140 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043bb8a_owner
{
public:
	int fn_0043bb8a();

	char	pad00[0x140];
	int	m_140;
};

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

// FUNCTION: STARFLEETOP 0x0043bfc1
int tHelmOfficerSystem::fn_0043bfc1()
{
	return field_ec || field_ed;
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

// FUNCTION: STARFLEETOP 0x0043c057
float tHelmOfficerSystem::vfunction72()
{
	if (field_40 <= 0.0f)
		fn_0043c020();
	return tIndividualShipSystem::vfunction72();
}
