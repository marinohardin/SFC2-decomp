// Unit:      unsorted/fn_00418000.cpp
// Functions: 0x004182a8 to 0x00418430, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: each switch is explained in its header; they are for 0x00418430.
#define TENTITYSHIP_MESSAGE_MEMBERS
#define TENTITY_ESG_SLOT69_TAKES_FLOAT
#define TNETMSG_KWARPOUT_NO_CONSTRUCTOR
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Mine.h"
#include "unsorted/tEntity_Transporter.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tEngineeringOfficerSystem.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004182a8
bool tEngineeringOfficerSystem::fn_004182a8()
{
	if (field_b0 > 0)
	{
		field_b4.vfunction3((float)--field_b0);
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004182dd
void tEntityShip::fn_004182dd(int aType, tID aMineID, tPoint3 aPoint, int param_4)
{
	tEntity_Transporter *transporter = new tEntity_Transporter(fn_00754a9b(), aPoint);
	if (transporter)
	{
		static tObject_0040ce21 marker("Transporting plastic explosives!");
		transporter->fID = g_008e1060.mGetNextPlayerID();
		transporter->fn_0041089e(&fCurrPos);
		g_008e1060.mAddEntity(transporter);
	}
	tEntity_Mine *mine = new tEntity_Mine;
	if (mine)
	{
		static tObject_0040ce21 marker("Mining!");
		mine->fID = aMineID;
		mine->fn_0041089e(&aPoint);
		mine->fn_00412981(fID);
		mine->fn_00412999(aType);
		mine->fn_004129e2();
		g_008e1060.mAddEntity(mine);
	}
}

#include "Source/entity/tNetMsg_kDamage.h"
#include "Source/network/tNetMsg_Header.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_00432316_owner.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tBridgeGroupSystem.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tEntity_ADDBlast.h"
#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kAdjustSpeed.h"
#include "unsorted/tNetMsg_kBreakDown.h"
#include "unsorted/tNetMsg_kCaptureShip.h"
#include "unsorted/tNetMsg_kCorrectPos.h"
#include "unsorted/tNetMsg_kCreateDirect.h"
#include "unsorted/tNetMsg_kCreateESG.h"
#include "unsorted/tNetMsg_kCreatePPDFire.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetMsg_kCreateSeekerAtPoint.h"
#include "unsorted/tNetMsg_kDeepScan.h"
#include "unsorted/tNetMsg_kEnableShipModeChange.h"
#include "unsorted/tNetMsg_kHoldPosition.h"
#include "unsorted/tNetMsg_kKillEntity.h"
#include "unsorted/tNetMsg_kLayMine.h"
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tNetMsg_kMoveTo.h"
#include "unsorted/tNetMsg_kOrbit.h"
#include "unsorted/tNetMsg_kRotateTractor.h"
#include "unsorted/tNetMsg_kSelectTarget.h"
#include "unsorted/tNetMsg_kSendVoice.h"
#include "unsorted/tNetMsg_kShipCanTarget.h"
#include "unsorted/tNetMsg_kShipTargetable.h"
#include "unsorted/tNetMsg_kTransportBomb.h"
#include "unsorted/tNetMsg_kTransportMen.h"
#include "unsorted/tNetMsg_kUpdateCloakStatus.h"
#include "unsorted/tNetMsg_kUpdateInternals.h"
#include "unsorted/tNetMsg_kWarpOut.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShipSystemManager.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTacticalStoresManager.h"

tEntity_DirectFire* dc_CreateDirectFire();
tEntity_PPDFire* dc_CreatePPDFire();
tEntity_ESG* dc_CreateESG();
tEntity_Seeker* dc_CreateSeeker();
tEntity_HellboreSeeker* dc_CreateHellboreSeeker();
tEntity_DriftingSeeker* dc_CreateDriftingSeeker();

extern int32 gValue_0090b670;
extern float g_0090bedc;
extern int g_008e0db8;	// HYPOTHESIS: the network time of the last position message

// HYPOTHESIS: an inline getter of the original, so that the reference below binds to a copy, which
// 0x00418430 keeps in a register. The original name is not known.
static inline float fn_inline_0090bedc()
{
	return g_0090bedc;
}

// HYPOTHESIS: the ship's message handler: the orders, shots, seekers and corrections the network
// sends for this ship; what it does not know goes to the ship's two message managers and then to
// tPhysicalEntity's handler. The message structs and their vftables name the cases.
// FUNCTION: STARFLEETOP 0x00418430
void tEntityShip::vfunction7(tObject_0041018e_arg *param_1, int param_2)
{
	switch ((signed char)param_1->fType)
	{
	case 1:
	{
		tShipSystems *&systems = (tShipSystems *&)field_ad4;
		int helm = systems->vfunction80();
		if (systems->vfunction44() && helm)
			break;
		tNetMsg_kAdjustSpeed msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		fn_00416bea(msg.field_0x4);
		break;
	}
	case 2:
	{
		tShipSystems *&systems = (tShipSystems *&)field_ad4;
		int helm = systems->vfunction80();
		if (systems->vfunction44() && helm)
			break;
		tNetMsg_kAdjustSpeed msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		if (msg.field_0x4 > 0.0f)
			fn_004198e0();
		else
			fn_0041994b();
		break;
	}
	case 3:
	{
		tNetMsg_kBreakDown msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		((tShipSystems *)field_ad4)->vfunction25((char *)&msg);
		if (msg.field_6 == 1)
		{
			g_0084b47c->vfunction7(0x3a, fID);

			fn_00415628(msg.field_4, 0);
			tIndividualShipSystem *first = (tIndividualShipSystem *)((tShipSystems *)field_ad4)->vfunction59();
			tIndividualShipSystem *second = (tIndividualShipSystem *)((tShipSystems *)field_ad4)->vfunction60();
			tIndividualShipSystem *third = (tIndividualShipSystem *)((tShipSystems *)field_ad4)->vfunction61();
			if (first)
			{
				int damage = (int)(first->vfunction10() * 0.4f);
				first->vfunction53(damage);
			}
			if (second)
			{
				int damage = (int)(second->vfunction10() * 0.4f);
				second->vfunction53(damage);
			}
			if (third)
			{
				int damage = (int)(third->vfunction10() * 0.4f);
				third->vfunction53(damage);
			}
			((tShipSystems *)field_ad4)->vfunction145(0, 2, 0, 1, -1);
		}
		break;
	}
	case 4:
	{
		if (g_008e1060.fn_004235fa(fID) && gValue_0090b670 != 2)
			break;
		tNetMsg_kCorrectPos msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		tEntityShip ship;
		ship.field_0x17c = vfunction55();
		ship.fn_00417d3f(msg.field_4);
		ship.field_8d8.mSet(0.0f, 0.0f, 0.0f);
		ship.field_8cc.mSet(0.0f, 0.0f, 0.0f);
		ship.field_0x92 = msg.field_10;
		ship.field_0x90 = msg.field_12;
		ship.field_0x94 = msg.field_14;
		ship.fn_inline_8b0(msg.field_18);
		ship.fn_inline_8a8(msg.field_1c);
		ship.fn_inline_8ac(msg.field_20);
		ship.fn_inline_8a0(msg.field_24);
		ship.fn_inline_8a4(msg.field_28);
		ship.fn_inline_8b8(msg.field_2c);
		ship.fn_inline_8b4(msg.field_30);
		double now = ((fn_00432316_owner *)&gNetControl)->fn_00432316();
		const float &delay = gNetControl.fn_004343a3();
		const float &step = fn_inline_0090bedc();
		double elapsed = (now - (((tNetMsg_Header *)param_1)->field_8 + delay)) * 0.001;
		elapsed *= step;
		if (elapsed < -0.05f || elapsed > 1.0)
			break;
		g_008e0db8 = (int)now;
		tPoint3 move;
		ship.vfunction73(&move, (float)elapsed);
		tPoint3 current = fCurrPos;
		tPoint3 target = ship.fCurrPos + move;
		tPoint3 difference = target - current;
		if (difference.mLength() > 10.0f)
		{
			fn_00417d3f(target);
			fn_00419818(tPoint3(0.0f, 0.0f, 0.0f));
		}
		else
			fn_00419818(difference);
		short heading = ship.field_0x90;
		short own = field_0x90;
		short turn = heading - own;
		if (gValue_0090b670 != 2)
		{
			if (turn <= 227 && turn >= -227)
				fn_00419873(0, turn, 0);
			else
			{
				heading &= kAngleMask;
				field_0x92 = 0;
				field_0x90 = heading;
				field_0x94 = 0;
			}
		}
		break;
	}
	case 5:
	{
		tNetMsg_kCaptureShip msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		tBridgeGroupSystem *bridge = (tBridgeGroupSystem *)((tShipSystems *)field_ad4)->vfunction84();
		if (bridge)
		{
			fn_00419e4a(0x26);
			bridge->fn_00437db7(msg.field_4);
			vfunction52();
			vfunction51();
		}
		break;
	}
	case 6:
	{
		tNetMsg_kCreateDirect msg;
		tShipSystems *&systems = (tShipSystems *&)field_ad4;
		if (systems->vfunction44())
			break;
		msg.mStreamFrom((const unsigned char *)param_2);
		tBaseWeapon *weapon = (tBaseWeapon *)systems->vfunction148((signed char)msg.field_0xd);
		if (!weapon)
			break;
		if (weapon->fWeaponType != (signed char)msg.field_0xc)
			g_008e1060.fn_00423598(fID);
		tEntity_DirectFire *shot = dc_CreateDirectFire();
		if (!shot)
			break;
		shot->vfunction67(msg.field_0x8, fID, msg.field_0x4, (signed char)msg.field_0xc, msg.field_0xe, (int *)weapon, msg.field_0x14, (float)msg.field_0x10);
		g_008e1060.mAddEntity(shot);
		double now = g_00c7c148;
		switch ((signed char)msg.field_0xc)
		{
		case 12:
			if (fn_0041689a(0) < now)
			{
				g_0084b47c->vfunction7(9, fID);
				fn_004168b5(now + 100000.0, 0);
			}
			break;
		case 8:
			if (fn_0041689a(1) < now)
			{
				g_0084b47c->vfunction7(1, fID);
				fn_004168b5(now + 100000.0, 1);
			}
			break;
		case 9:
			if (fn_0041689a(2) < now)
			{
				g_0084b47c->vfunction7(2, fID);
				fn_004168b5(now + 100000.0, 2);
			}
			break;
		case 10:
			if (fn_0041689a(3) < now)
			{
				g_0084b47c->vfunction7(3, fID);
				fn_004168b5(now + 100000.0, 3);
			}
			break;
		case 11:
			if (fn_0041689a(4) < now)
			{
				g_0084b47c->vfunction7(4, fID);
				fn_004168b5(now + 100000.0, 4);
			}
			break;
		case 13:
			if (fn_0041689a(0x95) < now)
			{
				g_0084b47c->vfunction7(0x95, fID);
				fn_004168b5(now + 100000.0, 0x95);
			}
			break;
		case 14:
			if (fn_0041689a(0x94) < now)
			{
				g_0084b47c->vfunction7(0x94, fID);
				fn_004168b5(now + 100000.0, 0x94);
			}
			break;
		case 19:
		case 20:
			g_0084b47c->vfunction7(0x16, fID);
			break;
		case 28:
			g_0084b47c->vfunction7(0x8c, fID);
			break;
		case 31:
			g_0084b47c->vfunction7(0x8d, fID);
			break;
		case 32:
			g_0084b47c->vfunction7(0x88, fID);
			break;
		case 33:
		case 34:
			g_0084b47c->vfunction7(4, fID);
			break;
		case 35:
			g_0084b47c->vfunction7(0x89, fID);
			break;
		case 36:
			g_0084b47c->vfunction7(0x8a, fID);
			break;
		}
		break;
	}
	case 12:
	{
		static tObject_0040ce21 marker("Conform or Die!");
		tNetMsg_kCreateSeekerAtPoint msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		tEntity_Seeker *seeker;
		switch (msg.fField0c)
		{
		case 0x15:
		case 0x16:
			g_0084b47c->vfunction7(0x17, fID);
			seeker = dc_CreateHellboreSeeker();
			break;
		case 0x25:
		case 0x26:
		case 0x27:
		case 0x28:
		case 0x29:
		case 0x2a:
		case 0x2b:
		case 0x2c:
		case 0x2d:
		case 0x2e:
		case 0x2f:
		case 0x31:
			g_0084b47c->vfunction7(8, fID);
		case 0x30:
			seeker = dc_CreateDriftingSeeker();
			break;
		case 0x39:
		{
			tEntity_ADDBlast *blast = new tEntity_ADDBlast;
			g_0084b47c->vfunction7(0x1f, fID);
			if (blast)
			{
				blast->fID = g_008e1060.mGetNextPlayerID();
				blast->fn_0041089e(&msg.fPoint);
				blast->vfunction23(msg.fField04);
				blast->vfunction24(fID);
				blast->vfunction25(msg.fField10);
				g_008e1060.mAddEntity(blast);
			}
			return;
		}
		default:
			seeker = dc_CreateSeeker();
			break;
		}
		if (!seeker)
			break;
		seeker->vfunction67(msg.fField08, fID, msg.fField04, msg.fField0c, msg.fField0d, 0, msg.fField14, (float)msg.fField10);
		seeker->fn_00417d3f(msg.fPoint);
		g_008e1060.mAddEntity(seeker);
		tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)field_ad4)->vfunction85();
		if (sensors && ((msg.fField0c >= 0x25 && msg.fField0c <= 0x2c) || msg.fField0c == 0x2f))
			sensors->fn_0043e0ed(msg.fField08);
		seeker->vfunction51();
		break;
	}
	case 11:
	{
		static tObject_0040ce21 marker("Release the Hounds!");
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		tNetMsg_kCreateSeeker msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		tBaseWeapon *weapon = (tBaseWeapon *)((tShipSystems *)field_ad4)->vfunction148((signed char)msg.field_0d);
		if (!weapon)
		{
			signed char type = msg.field_0c;
			if (type != 0x12 && type != 0x31 && type != 0x32 && type != 0x33 && type != 0x34)
				break;
		}
		else
		{
			signed char type = msg.field_0c;
			int kind = weapon->fWeaponType;
			if (kind != type && !(type >= 0 && type <= 5 && kind >= 0 && kind <= 5) && !(kind >= 0x39 && kind <= 0x3b && type == 5))
				g_008e1060.fn_00423598(fID);
		}
		tEntity_Seeker *seeker;
		switch ((signed char)msg.field_0c)
		{
		case 0x15:
		case 0x16:
			g_0084b47c->vfunction7(0x17, fID);
			seeker = dc_CreateHellboreSeeker();
			break;
		case 0x25:
		case 0x26:
		case 0x27:
		case 0x29:
		case 0x2a:
		case 0x2b:
		case 0x2c:
		case 0x2d:
		case 0x2e:
		case 0x2f:
		case 0x30:
		case 0x31:
			seeker = dc_CreateDriftingSeeker();
			break;
		case 0x17:
		case 0x18:
		case 0x19:
		case 0x1a:
		case 0x1b:
			g_0084b47c->vfunction7(5, fID);
			// HYPOTHESIS: the member is a count, not a flag.
			if (++*(unsigned char *)&field_87c > 2)
				*(unsigned char *)&field_87c = 0;
		default:
			seeker = dc_CreateSeeker();
			break;
		}
		if (!seeker)
			break;
		seeker->vfunction67(msg.field_08, fID, msg.field_04, (signed char)msg.field_0c, msg.field_0e, (int *)weapon, msg.field_12, (float)msg.field_10);
		g_008e1060.mAddEntity(seeker);
		tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)field_ad4)->vfunction85();
		if (sensors && (((signed char)msg.field_0c >= 0x25 && (signed char)msg.field_0c <= 0x2c) || (signed char)msg.field_0c == 0x2f))
			sensors->fn_0043e0ed(msg.field_08);
		seeker->vfunction51();
		switch ((signed char)msg.field_0c)
		{
		case 0x25:
		case 0x26:
		case 0x27:
		case 0x29:
		case 0x2a:
		case 0x2b:
		case 0x2c:
		case 0x2d:
		case 0x2e:
		case 0x2f:
			g_0084b47c->vfunction7(8, fID);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 0x28:
			g_0084b47c->vfunction7(7, fID);
			break;
		case 6:
			g_0084b47c->vfunction7(0x98, fID);
			break;
		case 7:
			g_0084b47c->vfunction7(0x96, fID);
			break;
		case 0xf:
		case 0x10:
		case 0x12:
			g_0084b47c->vfunction7(6, fID);
			break;
		case 0x11:
			g_0084b47c->vfunction7(0x8b, fID);
			break;
		}
		break;
	}
	case 7:
	{
		tNetMsg_kCreatePPDFire msg;
		tShipSystems *&systems = (tShipSystems *&)field_ad4;
		if (systems->vfunction44())
			break;
		msg.mStreamFrom((const unsigned char *)param_2);
		tBaseWeapon *weapon = (tBaseWeapon *)systems->vfunction148((signed char)msg.field_0xd);
		if (!weapon)
			break;
		if (weapon->fWeaponType != (signed char)msg.field_0xc)
			g_008e1060.fn_00423598(fID);
		tEntity_PPDFire *shot = dc_CreatePPDFire();
		if (!shot)
			break;
		shot->vfunction67(msg.field_0x8, fID, msg.field_0x4, (signed char)msg.field_0xc, msg.field_0xe, (int *)weapon, msg.field_0x14, (float)msg.field_0x10);
		g_008e1060.mAddEntity(shot);
		return;
	}
	case 8:
	{
		tNetMsg_kCreateESG msg;
		tShipSystems *&systems = (tShipSystems *&)field_ad4;
		if (systems->vfunction44())
			break;
		msg.mStreamFrom((const unsigned char *)param_2);
		int weapon = systems->vfunction148((signed char)msg.field_0c);
		if (!weapon)
			break;
		tEntity_ESG *field = dc_CreateESG();
		if (!field)
			break;
		field->vfunction70(msg.field_08, fID, msg.field_04, msg.field_0d, (int *)weapon, msg.field_14, (float)msg.field_10);
		((tFx_Base *)field->vfunction69())->vfunction7(msg.field_18);
		g_008e1060.mAddEntity(field);
		return;
	}
	case 15:
	{
		tNetMsg_kDamage msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		vfunction26(msg.fDirection, msg.fAmount, msg.fSeed, msg.fFlags, msg.fID);
		break;
	}
	case 16:
	{
		tNetMsg_kEnableShipModeChange msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		((tShipSystems *)field_ad4)->vfunction24((tObject_004498e2_msg *)&msg);
		if (msg.field_8 == true && msg.field_4 == 0)
			g_0084b47c->vfunction7(0x37, fID);
		break;
	}
	case 0x38:
	{
		tNetMsg_kWarpOut msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		if (fID && !field_a8c)
			g_0084b47c->vfunction7(0x40, fID);
		field_a8c = 1;
	}
	case 0x15:
	{
		tNetMsg_kKillEntity msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		if (!g_008e1060.fn_004235fa(fID))
		{
			field_add = msg.field_0x4;
			vfunction5();
		}
		break;
	}
	case 0x16:
	{
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		tNetMsg_kHoldPosition msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		fn_0041563f(msg.field_4);
		break;
	}
	case 0x17:
	{
		tNetMsg_kLayMine msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		// MATCH-ONLY: 0x00417d69 is claimed with an int for the kind; the original pushes the byte
		// as it lies.
		fn_00417d69(msg.field_4, msg.field_10, *(int *)&msg.field_14, *(bool *)&msg.field_15);
		break;
	}
	case 0x18:
	{
		tNetMsg_kMoveInDirection msg;
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		msg.mStreamFrom((const unsigned char *)param_2);

		fn_00415628(msg.field_0x4, msg.field_0x6);
		break;
	}
	case 0x19:
	{
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		tNetMsg_kMoveTo msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		fn_004155c1(&msg.field_4);
		break;
	}
	case 0x1a:
	{
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		tNetMsg_kOrbit msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		fn_00415652(msg.field_4);
		break;
	}
	case 0x1c:
	{
		tNetMsg_kRotateTractor msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		tTractorSystem *tractor = (tTractorSystem *)((tShipSystems *)field_ad4)->vfunction76();
		if (tractor)
			tractor->field_14c = (unsigned char)msg.field_4;
		break;
	}
	case 0x1d:
	{
		static tObject_0040ce21 marker("No. Not Him ... HIM!");
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		tNetMsg_kSelectTarget msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		((tObject_0042496f *)this)->fn_004168ff(msg.field_4);
		break;
	}
	case 0x22:
		fn_00416bea(0.0f);
		break;
	case 0x23:
	{
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		tNetMsg_kTransportBomb msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		fn_004182dd(msg.field_4, msg.field_8, msg.field_c, msg.field_18);
		break;
	}
	case 0x24:
	{
		if (((tShipSystems *)field_ad4)->vfunction44())
			break;
		tNetMsg_kTransportMen msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		fn_00417ee8(msg.field_4, msg.field_8, msg.field_10, msg.field_c, msg.field_14);
		int to = msg.field_c;
		int count = msg.field_10;
		int from = msg.field_8;
		tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_0042496f(to);
		if (target)
			target->fn_004102d9(0x10000, count, from, to, 0);
		break;
	}
	case 0x26:
	{
		tNetMsg_kUpdateInternals msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		((tShipSystems *)field_ad4)->vfunction15(&msg);
		break;
	}
	case 0x27:
	{
		tNetMsg_kDeepScan msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		vfunction53(msg.fID);
		field_ad4->vfunction11(msg.fID);
		break;
	}
	case 0x3e:
	{
		tNetMsg_kShipTargetable msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		if (msg.field_4)
			fProperties |= 2;
		else
			fProperties &= ~2;
		break;
	}
	case 0x3f:
	{
		tNetMsg_kShipCanTarget msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		if (msg.field_4)
			fProperties |= 0x10;
		else
			fProperties &= ~0x10;
		break;
	}
	case 0x40:
	{
		c_0046aa10_message msg;
		msg.id = 0x10019;
		fn_0046aa2b(&msg);
		break;
	}
	case 0x67:
	{
		tNetMsg_kSendVoice msg;
		msg.mStreamFrom((const unsigned char *)param_2);
		if (fID == msg.field_4)
		{
			if (msg.field_c)
			{
				if (this == g_008e1060.mGetPlayersControledEntity())
					g_p0096d5d8->fn_00510aa6(msg.field_8);
			}
			else
				fn_00419e4a(msg.field_8);
		}
		break;
	}
	case 0x6b:
	{
		if (g_008e1060.fn_004235fa(fID))
			break;
		tCloakSystem *cloak = (tCloakSystem *)((tShipSystems *)field_ad4)->vfunction96();
		if (cloak)
		{
			tNetMsg_kUpdateCloakStatus msg;
			msg.mStreamFrom((const unsigned char *)param_2);
			cloak->vfunction103(msg.field_0x4);
		}
		break;
	}
	default:
	{
		tShipSystemManager *manager = ((tShipSystems *)field_ad4)->vfunction53();
		if (manager && manager->fn_00442d16(param_1, (const unsigned char *)param_2))
			break;
		tTacticalStoresManager *stores = ((tShipSystems *)field_ad4)->vfunction54();
		if (stores && stores->fn_00441dfd(param_1, (const unsigned char *)param_2))
			break;
		tPhysicalEntity::vfunction7(param_1, param_2);
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00419815 _$E22

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00419816 _$E21

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00419817 _$E20
