//	tActualPlayer.cpp: tActualPlayer (RTTI, vtable 0x007a0d4c); original file unknown.

#include "unsorted/tActualPlayer.h"
#include "unsorted/fn_00450af3_tree.h"	// MATCH-ONLY: the claimed assignment of the notifiees' set
#include "unsorted/fn_004a46cd_object.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tAntiDroneRack.h"
#include "unsorted/tBatterySystem.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tDamageControlSystem.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tPlasmaDRackTube.h"
#include "unsorted/tProbeSystem.h"
#include "unsorted/tScienceOfficerSystem.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/tWeaponsOfficerSystem.h"

class fn_004a7639_Object;
void fn_0048f689( fn_004a7639_Object *aObject );

// Slot 3 of the vtable. The argument is the ship 0x004a20ad follows.
// FUNCTION: STARFLEETOP 0x004a12ba
void tActualPlayer::vfunction4(int aArg)
{
	(tValue<long> &)field_0xbcc = gObject_0092deb4->vfunction39();
	field_0x1778 = false;
	field_0x18a0 = 0;
	field_0x18bc.vfunction3(0.0f);
	field_0xe74 = field_0x18bc;
	field_0xe98 = field_0x18bc;
	field_0xebc = field_0x18bc;
	field_0xee0 = field_0x18bc;
	field_0xd54 = field_0x18bc;
	field_0xd78 = field_0x18bc;
	field_0xd9c = field_0x18bc;
	field_0xdc0 = field_0x18bc;
	field_0xde4 = field_0x18bc;
	field_0xe08 = field_0x18bc;
	field_0xe2c = field_0x18bc;
	field_0xe50 = field_0x18bc;
	field_0xf04 = field_0x18bc;
	field_0xc34 = field_0x18bc;
	field_0xc58 = field_0x18bc;
	field_0xc7c = field_0x18bc;
	field_0xca0 = field_0x18bc;
	field_0x6cc = field_0x18bc;
	field_0xfdc = field_0x18bc;
	field_0x1000 = field_0x18bc;
	field_0x1024 = field_0x18bc;
	field_0x1048 = field_0x18bc;
	field_0xf28 = field_0x18bc;
	field_0xf4c = field_0x18bc;
	field_0xf70 = field_0x18bc;
	field_0xf94 = field_0x18bc;
	field_0x106c = field_0x18bc;
	field_0x1090 = field_0x18bc;
	field_0x10b4 = field_0x18bc;
	field_0x10d8 = field_0x18bc;
	field_0x10fc = field_0x18bc;
	field_0x1120 = field_0x18bc;
	field_0x1144 = field_0x18bc;
	field_0x1168 = field_0x18bc;
	field_0x118c = field_0x18bc;
	field_0x11b0 = field_0x18bc;
	field_0x11d4 = field_0x18bc;
	field_0x11f8 = field_0x18bc;
	field_0x1220 = field_0x18a0;
	field_0x123c = field_0x18a0;
	field_0x12f8 = field_0x18bc;
	field_0x131c = field_0x18bc;
	field_0x1340 = field_0x18bc;
	field_0x1364 = field_0x18bc;
	field_0x1388 = field_0x18bc;
	field_0x13ac = field_0x18bc;
	field_0x13d0 = field_0x18bc;
	field_0x13f4 = field_0x18bc;
	field_0x1418 = field_0x18bc;
	field_0x143c = field_0x18bc;
	field_0x1460 = field_0x18bc;
	field_0x1484 = field_0x18bc;
	field_0x14a8 = field_0x18bc;
	field_0x14cc = field_0x18bc;
	field_0x14f0 = field_0x18bc;
	field_0x1514 = field_0x18bc;
	field_0x1538 = field_0x18bc;
	field_0x155c = field_0x18bc;
	field_0x1580 = field_0x18bc;
	field_0x15a4 = field_0x18bc;
	field_0x15c8 = field_0x18bc;
	field_0x15ec = field_0x18bc;
	field_0x1610 = field_0x18bc;
	field_0x1634 = field_0x18bc;
	field_0x1658 = field_0x18bc;
	field_0x167c = field_0x18bc;
	field_0x16a0 = field_0x18bc;
	field_0x16c4 = field_0x18bc;
	field_0x16e8 = field_0x18bc;
	field_0x170c = field_0x18bc;
	field_0x1730 = field_0x18bc;
	field_0x1754 = field_0x18bc;
	((fn_004a46cd_object &)field_0xc18).fn_004a46cd(0);

	fn_00482c00(&field_0xbcc, "PlayerRace");
	fn_00482c00(&field_0xbfc, "WeaponArc");
	fn_00482c00(&field_0xc18, "WeaponHealth");
	fn_00482c00(&field_0xc34, "DisruptStatus1");
	fn_00482c00(&field_0xc58, "DisruptStatus2");
	fn_00482c00(&field_0xc7c, "DisruptStatus3");
	fn_00482c00(&field_0xca0, "DisruptStatus4");
	fn_00482c00(&field_0x6cc, "ShuttleStatus1");
	fn_00482c00(&field_0xcc4, "ESGStatus1");
	fn_00482c00(&field_0xce8, "ESGStatus2");
	fn_00482c00(&field_0xd0c, "ESGStatus3");
	fn_00482c00(&field_0xd30, "ESGStatus4");
	fn_00482c00(&field_0xd54, "FusionStatus1");
	fn_00482c00(&field_0xd78, "FusionStatus2");
	fn_00482c00(&field_0xd9c, "FusionStatus3");
	fn_00482c00(&field_0xdc0, "FusionStatus4");
	fn_00482c00(&field_0xde4, "HellStatus");
	fn_00482c00(&field_0xe08, "HellStatus2");
	fn_00482c00(&field_0xe2c, "HellStatus3");
	fn_00482c00(&field_0xe50, "HellStatus4");
	fn_00482c00(&field_0xe74, "MissileStatus1");
	fn_00482c00(&field_0xe98, "MissileStatus2");
	fn_00482c00(&field_0xebc, "MissileStatus3");
	fn_00482c00(&field_0xee0, "MissileStatus4");
	fn_00482c00(&field_0xf04, "MultStatus1");
	fn_00482c00(&field_0xfdc, "PhotonStatus1");
	fn_00482c00(&field_0x1000, "PhotonStatus2");
	fn_00482c00(&field_0x1024, "PhotonStatus3");
	fn_00482c00(&field_0x1048, "PhotonStatus4");
	fn_00482c00(&field_0xf28, "PlasmaStatus1");
	fn_00482c00(&field_0xf4c, "PlasmaStatus2");
	fn_00482c00(&field_0xf70, "PlasmaStatus3");
	fn_00482c00(&field_0xf94, "PlasmaStatus4");
	fn_00482c00(&field_0x106c, "PPDStatus1");
	fn_00482c00(&field_0x1090, "PPDStatus2");
	fn_00482c00(&field_0x10b4, "PPDStatus3");
	fn_00482c00(&field_0x10d8, "PPDStatus4");
	fn_00482c00(&field_0x118c, "AMDStatus1");
	fn_00482c00(&field_0x10fc, "PlasmaDStatus1");
	fn_00482c00(&field_0x12f8, "PhaserAStatus1");
	fn_00482c00(&field_0x131c, "PhaserAStatus2");
	fn_00482c00(&field_0x1340, "PhaserAStatus3");
	fn_00482c00(&field_0x1364, "PhaserAStatus4");
	fn_00482c00(&field_0x1388, "PhaserBStatus1");
	fn_00482c00(&field_0x13ac, "PhaserBStatus2");
	fn_00482c00(&field_0x13d0, "PhaserBStatus3");
	fn_00482c00(&field_0x13f4, "PhaserBStatus4");
	fn_00482c00(&field_0x1418, "ESGLanceStatus1");
	fn_00482c00(&field_0x143c, "ESGLanceStatus2");
	fn_00482c00(&field_0x1460, "ESGLanceStatus3");
	fn_00482c00(&field_0x1484, "ESGLanceStatus4");
	fn_00482c00(&field_0x14a8, "PlasmaXStatus1");
	fn_00482c00(&field_0x14cc, "PlasmaXStatus2");
	fn_00482c00(&field_0x14f0, "PlasmaXStatus3");
	fn_00482c00(&field_0x1514, "PlasmaXStatus4");
	fn_00482c00(&field_0x1538, "PlasmaEStatus1");
	fn_00482c00(&field_0x155c, "PlasmaEStatus2");
	fn_00482c00(&field_0x1580, "PlasmaEStatus3");
	fn_00482c00(&field_0x15a4, "PlasmaEStatus4");
	fn_00482c00(&field_0x15c8, "PhotonHStatus1");
	fn_00482c00(&field_0x15ec, "PhotonHStatus2");
	fn_00482c00(&field_0x1610, "PhotonHStatus3");
	fn_00482c00(&field_0x1634, "PhotonHStatus4");
	fn_00482c00(&field_0x1658, "DisruptHStatus1");
	fn_00482c00(&field_0x167c, "DisruptHStatus2");
	fn_00482c00(&field_0x16a0, "DisruptHStatus3");
	fn_00482c00(&field_0x16c4, "DisruptHStatus4");
	fn_00482c00(&field_0x16e8, "TRBeamStatus1");
	fn_00482c00(&field_0x170c, "TRBeamStatus2");
	fn_00482c00(&field_0x1730, "TRBeamStatus3");
	fn_00482c00(&field_0x1754, "TRBeamStatus4");
	fn_00482c00(&field_0x7bc, "ScanPower");
	fn_00482c00(&field_0x6f0, "CloakPower");
	fn_00482c00(&field_0x714, "CloakStatus");
	fn_00482c00(&field_0x52c, "EngineDoubling");

	fn_004a282c();
	fn_004a20ad((tEntityShip *)aArg);

	fn_00482c00(&field_0x194c, "MovementCost");
	fn_00482c00(&field_0x19b8, "ShieldPower");
	fn_00482c00(&field_0x19dc, "ESGCapacitor");
	fn_00482c00(&field_0x1a00, "ExcessPower");
	fn_00482c00(&field_0x1a6c, "WeaponPower");
	fn_00482c00(&field_0x1a90, "TractorPower");
	fn_00482c00(&field_0x1ab4, "OtherSysPower");
	fn_00482c00(&field_0x1ad8, "ElecWarPower");
	fn_00482c00(&field_0x1afc, "HeavyWeaponPower");
	fn_00482c00(&field_0x1b20, "DesiredTractor");
	fn_00482c00(&field_0x1b44, "DesiredOtherSys");
	fn_00482c00(&field_0x1b68, "DesiredElecWar");
	fn_00482c00(&field_0x1b8c, "SystemPower");
	fn_00482c00(&field_0x1bb0, "DesireSystemPower");
	fn_00482c00(&field_0x1a24, "TotalDesiredSystemPower");
	fn_00482c00(&field_0x1a48, "TotalPowerUsed");
	fn_00482c00(&field_0x1904, "SpeedPower");
	fn_00482c00(&field_0x1928, "DesireSpeed");
	fn_00482c00(&field_0x1970, "DesireShield");
	fn_00482c00(&field_0x1bd4, "DesiredPhaser");
	fn_00482c00(&field_0x1bf8, "HealthBar");
	fn_00482c00(&field_0x1c1c, "BatteryIndicator");
	fn_00482c00(&field_0x1994, "DesiredESGRate");
	fn_00482c00(&field_0x1c40, "PowerBar");
	fn_00482c00(&field_0x1c64, "PlayerShipPower");
	fn_00482c00(&field_0x1df8, "HETBar");
	fn_00482c00(&field_0x1c80, "NumMissiles");
	fn_00482c00(&field_0x1c9c, "NumFighters");
	fn_00482c00(&field_0x1cb8, "NumShuttles");
	fn_00482c00(&field_0x1cd4, "NumWeasels");
	fn_00482c00((tValue<long> *)field_0x510, "NumPlasma");
	fn_00482c00(&field_0x1cf0, "NumAwayTeams");
	fn_00482c00(&field_0x1d0c, "NumBombs");
	fn_00482c00(&field_0x1d44, "ECMstatus");
	fn_00482c00(&field_0x1d68, "ECCMstatus");
	fn_00482c00(&field_0x1d8c, "TargetECM");
	fn_00482c00(&field_0x1db0, "TargetECCM");
	fn_00482c00(&field_0x1dd4, "ShieldEnergy");
	fn_00482c00(&field_0x1d28, "QuickCharge");
	fn_00482c00(&field_0x1fd4, "TractorReady");
	fn_00482c00(&field_0x1e5c, "NumProbes");
	fn_00482c00(&field_0x1e78, "ProbeEnergy");
	fn_00482c00(&field_0x1e1c, "NumMines");
	fn_00482c00(&field_0x1e38, "MineTime");
	fn_00482c00(&field_0xfb8, "PseudoGauge");
	fn_00482c00(&field_0x1e9c[0], "Transporter1");
	fn_00482c00(&field_0x1e9c[1], "Transporter2");
	fn_00482c00(&field_0x1e9c[2], "Transporter3");
	fn_00482c00(&field_0x1e9c[3], "Transporter4");
	fn_00482c00(&field_0x1e9c[4], "Transporter5");
	fn_00482c00(&field_0x1e9c[5], "Transporter6");
	fn_00482c00(&field_0x1f8c, "NumSpareParts");
	fn_00482c00(&field_0x1fb0, "RepairProgress");
	fn_00482c00(&field_0x1ff8, "EngineRepairProg");
}

// FUNCTION: STARFLEETOP 0x004a203a
void tActualPlayer::vfunction27()
{
	field_0x40c.vfunction3(0);
	field_0x1b4.vfunction3(0);
	field_0x4c.vfunction3(0);
	field_0xb8.vfunction3(0);
	field_0xdc.vfunction3(0);
	field_0xe8.vfunction3(0);
	field_0x3f4.vfunction3(0);
}

// HYPOTHESIS: not exact by one call (5 bytes): VC6 merges the call for field_0x604 with the last one
// of the else arm, and the original keeps both. It keeps both here too when the radio shadows' call
// names another symbol, so the original probably calls a function of their own that the linker folded
// into 0x004a68e2; its name is not known. The function's other if/else pairs fit that: each ends both
// arms on shadows of one class, and the original merges those calls. Further builds ruled out the
// spelling: goto, switch, loops, a second test, an inline wrapper, a member pointer, a cast or a
// qualified call for field_0x604, and a local for field_0x18bc all merge the call as before.
// FUNCTION: STARFLEETOP 0x004a20ad
void tActualPlayer::fn_004a20ad( tEntityShip *aShip )
{
	m28 = aShip;
	if (aShip)
		field_0x2c = aShip->fID;
	field_0xbe8 = 0;
	field_0xbec = 0;
	field_0xbf0 = 0;
	field_0xbf4 = 0;
	field_0xbf8 = 0;
	field_0x7f8.fn_004a68e2(&field_0x18bc);
	field_0x154.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction34());
	{
		tMinMaxFloat *value = ((tShipSystems *)aShip->field_ad4)->vfunction123();
		field_0x40c.vfunction3(0);
		field_0x400.fn_004a68e2(value);
		field_0x40c.vfunction3(value);
	}
	field_0x424.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction35());
	field_0x418.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction36());
	field_0x430.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction41());
	field_0x484.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction42());
	field_0x490.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction42());
	{
		tMinMaxFloat *value = ((tShipSystems *)aShip->field_ad4)->vfunction37();
		field_0x1b4.vfunction3(0);
		field_0x1a8.fn_004a68e2(value);
		field_0x1b4.vfunction3(value);
	}
	field_0x1c0.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction38());
	field_0x34.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction27());
	{
		tMinMaxFloat *value = ((tShipSystems *)aShip->field_ad4)->vfunction28();
		field_0x4c.vfunction3(0);
		field_0x40.fn_004a68e2(value);
		field_0x4c.vfunction3(value);
	}
	field_0x58.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction29());
	{
		tMinMaxFloat *value = ((tShipSystems *)aShip->field_ad4)->vfunction30();
		field_0xb8.vfunction3(0);
		field_0xac.fn_004a68e2(value);
		field_0xb8.vfunction3(value);
	}
	{
		tMinMaxFloat *value = ((tShipSystems *)aShip->field_ad4)->vfunction32();
		field_0xdc.vfunction3(0);
		field_0xc4.fn_004a68e2(value);
		field_0xdc.vfunction3(value);
	}
	field_0xf4.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction33());
	{
		tMinMaxFloat *value = ((tShipSystems *)aShip->field_ad4)->vfunction126();
		field_0xe8.vfunction3(0);
		field_0xd0.fn_004a68e2(value);
		field_0xe8.vfunction3(value);
	}
	field_0x148.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction131());

	tIndividualShipSystemList *list = ((tShipSystems *)aShip->field_ad4)->vfunction147();
	field_0x214.fn_004a68e2(&list->m4ec);
	field_0x268.fn_004a68e2(&list->m4a4);
	field_0x2bc.fn_004a68e2(&list->m538);
	field_0x310.fn_004a68e2(&list->m45c);
	field_0x364.fn_004a68e2(&list->m510);
	field_0x370.fn_004a68e2(&list->m4c8);
	field_0x37c.fn_004a68e2(&list->m55c);
	field_0x388.fn_004a68e2(&list->m480);
	field_0x394.fn_004a68e2(&list->m410);
	{
		tMinMaxFloat *value = &list->m434;
		field_0x3f4.vfunction3(0);
		field_0x3e8.fn_004a68e2(value);
		field_0x3f4.vfunction3(value);
	}

	tShuttleBaySystem *bay = (tShuttleBaySystem *)((tShipSystems *)aShip->field_ad4)->vfunction89();
	// What a shadow follows when the ship has no such system.
	tValue<long> *none = &field_0x18a0;
	field_0x4e0.fn_004a68e2(none);
	if (bay)
	{
		field_0x4f8.fn_004a68e2(bay->vfunction102());
		field_0x504.fn_004a68e2(bay->vfunction103());
	}
	else
	{
		field_0x4f8.fn_004a68e2(none);
		field_0x504.fn_004a68e2(none);
	}
	field_0x510 = (int)none;
	field_0x73c = 0;
	field_0x740 = 0;
	field_0x121c = 0;

	int i;
	for (i = 0; i < 6; ++i)
		field_0x804[i].fn_004a68e2(&field_0x18bc);
	tTransporterSystem *transporters = (tTransporterSystem *)((tShipSystems *)aShip->field_ad4)->vfunction88();
	if (transporters)
	{
		int count = transporters->dc_GetTransporterCount();
		if (count > 6)
			count = 6;
		for (i = 0; i < count; ++i)
		{
			field_0x804[i].fn_004a68e2(transporters->dc_GetTransporterTimer(i));
			field_0x804[i].fn_004a6c14(transporters->dc_GetTransporterStatus(i));
		}
	}
	field_0x514.fn_004a68e2(none);
	fn_0048f689(0);

	tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)aShip->field_ad4)->vfunction85();
	if (sensors)
	{
		field_0x548.fn_004a68e2(&sensors->field_8c);
		field_0x554.fn_004a68e2(&sensors->field_b0);
		field_0x560.fn_004a68e2(&sensors->field_d4);
		field_0x604.fn_004a68e2(&sensors->field_f8);
	}
	else
	{
		field_0x548.fn_004a68e2(&field_0x18bc);
		field_0x554.fn_004a68e2(&field_0x18bc);
	}
	field_0x6c0.fn_004a68e2(((tShipSystems *)aShip->field_ad4)->vfunction31());

	tTractorSystem *tractor = (tTractorSystem *)((tShipSystems *)aShip->field_ad4)->vfunction76();
	if (tractor)
		field_0x177c.fn_004a68e2(&tractor->field_a0);

	tProbeSystem *probes = (tProbeSystem *)((tShipSystems *)aShip->field_ad4)->vfunction99();
	if (probes)
	{
		field_0x7a4.fn_004a68e2(&probes->m_84);
		field_0x7b0.fn_004a68e2(&probes->m_a0);
	}
	else
	{
		field_0x7a4.fn_004a68e2(none);
		field_0x7b0.fn_004a68e2(&field_0x18bc);
	}

	tWeaponsOfficerSystem *weapons = (tWeaponsOfficerSystem *)((tShipSystems *)aShip->field_ad4)->vfunction79();
	if (weapons)
	{
		field_0x748.fn_004a68e2(&weapons->field_d8);
		field_0x798.fn_004a68e2(&weapons->field_b4);
	}
	else
	{
		field_0x748.fn_004a68e2(none);
		field_0x798.fn_004a68e2(&field_0x18bc);
	}

	field_0x7bc.vfunction5(0.0f);
	field_0x7bc.vfunction4(1.0f);
	tScienceOfficerSystem *science = (tScienceOfficerSystem *)((tShipSystems *)aShip->field_ad4)->vfunction83();
	if (science)
	{
		// The local decides the registers of the whole function: without it field_0x18a0's address
		// does not stay in ebx.
		float level = science->fn_0043c955();
		field_0x7bc.vfunction3(level);
	}
	else
		field_0x7bc.vfunction3(0.0f);

	tCommunicationsOfficerSystem *communications = (tCommunicationsOfficerSystem *)((tShipSystems *)aShip->field_ad4)->vfunction81();
	if (communications)
	{
		field_0x8ac.fn_004a68e2(&communications->field_c4);
		field_0x8fc.fn_004a68e2(&communications->field_104);
		field_0x94c.fn_004a68e2(&communications->field_144);
	}

	tHelmOfficerSystem *helm = (tHelmOfficerSystem *)((tShipSystems *)aShip->field_ad4)->vfunction80();
	if (helm)
		field_0x730.fn_004a68e2(&helm->field_100);

	tEngineeringOfficerSystem *engineering = (tEngineeringOfficerSystem *)((tShipSystems *)aShip->field_ad4)->vfunction77();
	if (engineering)
	{
		field_0x7e0.fn_004a68e2(&engineering->field_b4);
		field_0x7ec.fn_004a68e2(&engineering->field_d8);
	}
	field_0x1ff8.vfunction4(1.0f);

	tBatterySystem *battery = (tBatterySystem *)((tShipSystems *)aShip->field_ad4)->vfunction91();
	if (battery)
		field_0x520.fn_004a68e2(&battery->field_80);
	else
		field_0x520.fn_004a68e2(none);
}

// FUNCTION: STARFLEETOP 0x004a282c
void tActualPlayer::fn_004a282c()
{
	field_0x58.vfunction3(&field_0x194c);
	field_0x58.vfunction4("MovementCost");
	field_0xf4.vfunction3(&field_0x19b8);
	field_0xf4.vfunction4("ShieldPower");
	field_0x148.vfunction3(&field_0x19dc);
	field_0x154.vfunction3(&field_0x1a00);
	field_0x154.vfunction4("ExcessPower");
	field_0x214.vfunction3(&field_0x1a6c);
	field_0x214.vfunction4("WeaponPower");
	field_0x268.vfunction3(&field_0x1a90);
	field_0x268.vfunction4("TractorGauge");
	field_0x2bc.vfunction3(&field_0x1ab4);
	field_0x2bc.vfunction4("OtherSysPower");
	field_0x310.vfunction3(&field_0x1ad8);
	field_0x310.vfunction4("ElecWarPower");
	field_0x364.vfunction3(&field_0x1afc);
	field_0x370.vfunction3(&field_0x1b20);
	field_0x37c.vfunction3(&field_0x1b44);
	field_0x388.vfunction3(&field_0x1b68);
	field_0xa8c.fn_004a68e2(&field_0x17dc);
	field_0xa8c.vfunction3("TotalMarines");
	field_0x394.vfunction3(&field_0x1b8c);
	field_0x3e8.vfunction3(&field_0x1bb0);
	field_0x3f4.fn_004a68e2(&field_0x1bb0);
	field_0x1a8.vfunction3(&field_0x1a24);
	field_0x1b4.fn_004a68e2(&field_0x1a24);
	field_0x1c0.vfunction3(&field_0x1a48);
	field_0x1c0.vfunction4("TotalPowerUsed");
	field_0x34.vfunction3(&field_0x1904);
	field_0x40.vfunction3(&field_0x1928);
	field_0x4c.fn_004a68e2(&field_0x1928);
	field_0xc4.vfunction3(&field_0x1970);
	field_0xd0.vfunction3(&field_0x1994);
	field_0xdc.fn_004a68e2(&field_0x1970);
	field_0xe8.fn_004a68e2(&field_0x1994);
	field_0x400.vfunction3(&field_0x1bd4);
	field_0x40c.fn_004a68e2(&field_0x1bd4);
	field_0x424.vfunction3(&field_0x1bf8);
	field_0x418.vfunction3(&field_0x1c1c);
	field_0x430.vfunction3(&field_0x1c40);
	field_0x490.vfunction3("PowerBar");
	field_0x484.vfunction3(&field_0x1c64);
	field_0x730.vfunction3(&field_0x1df8);
	field_0x4e0.vfunction3(&field_0x1c80);
	field_0x4ec.vfunction3(&field_0x1c9c);
	field_0x4f8.vfunction3(&field_0x1cb8);
	field_0x504.vfunction3(&field_0x1cd4);
	field_0x514.vfunction3(&field_0x1d0c);
	field_0x99c.fn_004a68e2(&field_0x1788);
	field_0x99c.vfunction3("MissileReady");
	field_0x9ec.fn_004a68e2(&field_0x17a4);
	field_0x9ec.vfunction3("MissileReload");
	field_0xa3c.fn_004a68e2(&field_0x17c0);
	field_0xa3c.vfunction3("RackNumber");
	field_0xadc.fn_004a68e2(&field_0x17f8);
	field_0xadc.vfunction3("AMDReady");
	field_0xb2c.fn_004a68e2(&field_0x1814);
	field_0xb2c.vfunction3("AMDPerRack");
	field_0xb7c.fn_004a68e2(&field_0x1830);
	field_0xb7c.vfunction3("AMDReloads");
	field_0x1258.fn_004a68e2(&field_0x1220);
	field_0x1258.vfunction3("MaulerBattPower");
	field_0x12a8.fn_004a68e2(&field_0x123c);
	field_0x12a8.vfunction3("MaulerDamPower");
	field_0x548.vfunction3(&field_0x1d44);
	field_0x554.vfunction3(&field_0x1d68);
	field_0x560.vfunction3("A6_SENSOR", "ECMRadio", 1);
	field_0x604.vfunction3("A6_SENSOR", "ECCMRadio", 1);
	field_0x6a8.vfunction3(&field_0x1d8c);
	field_0x6b4.vfunction3(&field_0x1db0);
	field_0x6c0.vfunction3(&field_0x1dd4);
	field_0x520.vfunction3(&field_0x1d28);
	field_0x177c.vfunction3(&field_0x1fd4);
	field_0x7a4.vfunction3(&field_0x1e5c);
	field_0x7b0.vfunction3(&field_0x1e78);
	field_0x748.vfunction3("NumMines");
	field_0x798.vfunction3(&field_0x1e38);
	field_0x7f8.vfunction3(&field_0xfb8);
	for (int i = 0; i < 6; ++i)
		field_0x804[i].vfunction3(&field_0x1e9c[i]);
	field_0x7e0.vfunction3(&field_0x1f8c);
	field_0x7ec.vfunction3(&field_0x1fb0);
	field_0x8ac.vfunction3("CommText");
	field_0x8fc.vfunction3("CommText1");
	field_0x94c.vfunction3("CommText2");
}

// HYPOTHESIS: the object the vfunction5 family is given (the header calls it a ship); its class
// is not known. Only its no-argument slot 128 (+0x200), which returns an int, is used here.
class fn_004a2e75_Object
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
	virtual void vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();
	virtual void vfunction42();
	virtual void vfunction43();
	virtual void vfunction44();
	virtual void vfunction45();
	virtual void vfunction46();
	virtual void vfunction47();
	virtual void vfunction48();
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53();
	virtual void vfunction54();
	virtual void vfunction55();
	virtual void vfunction56();
	virtual void vfunction57();
	virtual void vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64();
	virtual void vfunction65();
	virtual void vfunction66();
	virtual void vfunction67();
	virtual void vfunction68();
	virtual void vfunction69();
	virtual void vfunction70();
	virtual void vfunction71();
	virtual void vfunction72();
	virtual void vfunction73();
	virtual void vfunction74();
	virtual void vfunction75();
	virtual void vfunction76();
	virtual void vfunction77();
	virtual void vfunction78();
	virtual void vfunction79();
	virtual void vfunction80();
	virtual void vfunction81();
	virtual void vfunction82();
	virtual void vfunction83();
	virtual void vfunction84();
	virtual void vfunction85();
	virtual void vfunction86();
	virtual void vfunction87();
	virtual void vfunction88();
	virtual void vfunction89();
	virtual void vfunction90();
	virtual void vfunction91();
	virtual void vfunction92();
	virtual void vfunction93();
	virtual void vfunction94();
	virtual void vfunction95();
	virtual void vfunction96();
	virtual void vfunction97();
	virtual void vfunction98();
	virtual void vfunction99();
	virtual void vfunction100();
	virtual void vfunction101();
	virtual void vfunction102();
	virtual void vfunction103();
	virtual void vfunction104();
	virtual void vfunction105();
	virtual void vfunction106();
	virtual void vfunction107();
	virtual void vfunction108();
	virtual void vfunction109();
	virtual void vfunction110();
	virtual void vfunction111();
	virtual void vfunction112();
	virtual void vfunction113();
	virtual void vfunction114();
	virtual void vfunction115();
	virtual void vfunction116();
	virtual void vfunction117();
	virtual void vfunction118();
	virtual void vfunction119();
	virtual void vfunction120();
	virtual void vfunction121();
	virtual void vfunction122();
	virtual void vfunction123();
	virtual void vfunction124();
	virtual void vfunction125();
	virtual void vfunction126();
	virtual void vfunction127();
	virtual void vfunction128();
	virtual int vfunction129();
	virtual void vfunction130();
	virtual void vfunction131();
	virtual void vfunction132();
	virtual void vfunction133();
	virtual void vfunction134();
	virtual void vfunction135();
	virtual void vfunction136();
	virtual void vfunction137();
	virtual void vfunction138();
	virtual tValue<long> *vfunction139();

	// HYPOTHESIS: non-virtual methods called by vfunction17; their neighbours in the exe belong
	// to tMaulerBeam, so the object may be one. The first returns a float.
	float fn_004e171a();
	long fn_004e1a60();
};

// FUNCTION: STARFLEETOP 0x004a2e75
void tActualPlayer::vfunction5(void *aObject)
{
	field_0xbec = &field_0xc34;
	field_0xbf0 = &field_0xc58;
	field_0xbf4 = &field_0xc7c;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0xca0;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a2ef3
void tActualPlayer::vfunction6(void *aObject)
{
	field_0xbec = &field_0xcc4;
	field_0xbf0 = &field_0xce8;
	field_0xbf4 = &field_0xd0c;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0xd30;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a2f71
void tActualPlayer::vfunction7(void *aObject)
{
	field_0xbec = &field_0xd54;
	field_0xbf0 = &field_0xd78;
	field_0xbf4 = &field_0xd9c;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0xdc0;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a2fef
void tActualPlayer::vfunction8(void *aObject)
{
	field_0xbec = &field_0xde4;
	field_0xbf0 = &field_0xe08;
	field_0xbf4 = &field_0xe2c;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0xe50;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

extern long gValue_0083bb28;

// FUNCTION: STARFLEETOP 0x004a306d
void tActualPlayer::vfunction9(void *aObject)
{
	field_0xbec = &field_0xe74;
	field_0xbf0 = &field_0xe98;
	field_0xbf4 = &field_0xebc;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0xee0;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
	field_0x73c = aObject;
	// HYPOTHESIS: the object's class is not known; three ints at +0x474, +0x47c and +0x480.
	field_0x17c0 = *(long *)((char *)aObject + 0x474);
	field_0x1788 = *(long *)((char *)field_0x73c + 0x47c) - gValue_0083bb28;
	field_0x17a4 = *(long *)((char *)field_0x73c + 0x480) - gValue_0083bb28;
}

// FUNCTION: STARFLEETOP 0x004a3150
void tActualPlayer::vfunction10()
{
	field_0xbe8 = 0;
	field_0xbec = &field_0xf04;
	tMinMaxFloat *value = &field_0xc34;
	field_0xbf0 = 0;
	field_0xbf4 = 0;
	field_0xbf8 = 0;
	value->vfunction3(0.0f);
	field_0xc58.vfunction3(0.0f);
	field_0xc7c.vfunction3(0.0f);
	field_0xca0.vfunction3(0.0f);
	field_0xcc4.vfunction3(0.0f);
	field_0xce8.vfunction3(0.0f);
	field_0xd0c.vfunction3(0.0f);
	field_0xd30.vfunction3(0.0f);
	field_0xd54.vfunction3(0.0f);
	field_0xd78.vfunction3(0.0f);
	field_0xd9c.vfunction3(0.0f);
	field_0xdc0.vfunction3(0.0f);
	field_0xde4.vfunction3(0.0f);
	field_0xe08.vfunction3(0.0f);
	field_0xe2c.vfunction3(0.0f);
	field_0xe50.vfunction3(0.0f);
	field_0xfdc.vfunction3(0.0f);
	field_0x1000.vfunction3(0.0f);
	field_0x1024.vfunction3(0.0f);
	field_0x1048.vfunction3(0.0f);
	field_0xf28.vfunction3(0.0f);
	field_0xf4c.vfunction3(0.0f);
	field_0xf70.vfunction3(0.0f);
	field_0xf94.vfunction3(0.0f);
	field_0x106c.vfunction3(0.0f);
	field_0x1090.vfunction3(0.0f);
	field_0x10b4.vfunction3(0.0f);
	field_0x10d8.vfunction3(0.0f);
	field_0x118c.vfunction3(0.0f);
	field_0x10fc.vfunction3(0.0f);
	field_0x12f8.vfunction3(0.0f);
	field_0x131c.vfunction3(0.0f);
	field_0x1340.vfunction3(0.0f);
	field_0x1364.vfunction3(0.0f);
	field_0x1388.vfunction3(0.0f);
	field_0x13ac.vfunction3(0.0f);
	field_0x13d0.vfunction3(0.0f);
	field_0x13f4.vfunction3(0.0f);
	field_0x1418.vfunction3(0.0f);
	field_0x143c.vfunction3(0.0f);
	field_0x1460.vfunction3(0.0f);
	field_0x1484.vfunction3(0.0f);
	field_0x14a8.vfunction3(0.0f);
	field_0x14cc.vfunction3(0.0f);
	field_0x14f0.vfunction3(0.0f);
	field_0x1514.vfunction3(0.0f);
	field_0x1538.vfunction3(0.0f);
	field_0x155c.vfunction3(0.0f);
	field_0x1580.vfunction3(0.0f);
	field_0x15a4.vfunction3(0.0f);
	field_0x15c8.vfunction3(0.0f);
	field_0x15ec.vfunction3(0.0f);
	field_0x1610.vfunction3(0.0f);
	field_0x1634.vfunction3(0.0f);
	field_0x1658.vfunction3(0.0f);
	field_0x167c.vfunction3(0.0f);
	field_0x16a0.vfunction3(0.0f);
	field_0x16c4.vfunction3(0.0f);
	field_0x16e8.vfunction3(0.0f);
	field_0x170c.vfunction3(0.0f);
	field_0x1730.vfunction3(0.0f);
	field_0x1754.vfunction3(0.0f);
}

// FUNCTION: STARFLEETOP 0x004a368d
void tActualPlayer::vfunction11(void *aObject)
{
	field_0xbe8 = aObject;
	if (aObject != 0)
	{
		field_0xbec = 0;
		field_0xbf0 = 0;
		field_0xbf4 = 0;
		field_0xbf8 = 0;
		field_0xc18 = fn_004a6f3d(aObject);
		field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
	}
}

// FUNCTION: STARFLEETOP 0x004a36f9
void tActualPlayer::vfunction12(void *aObject)
{
	field_0xbec = &field_0xfdc;
	field_0xbf0 = &field_0x1000;
	field_0xbf4 = &field_0x1024;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x1048;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3777
void tActualPlayer::vfunction13(void *aObject)
{
	field_0xbec = &field_0xf28;
	field_0xbf0 = &field_0xf4c;
	field_0xbf4 = &field_0xf70;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0xf94;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
	field_0x510 = (int)((fn_004a2e75_Object *)aObject)->vfunction139();
	field_0x7f8.fn_004a68e2((tNotifier *)((char *)aObject + 0x9c));
}

// FUNCTION: STARFLEETOP 0x004a3817
void tActualPlayer::vfunction15(void *aObject)
{
	field_0xbec = &field_0x118c;
	field_0xbf0 = &field_0x11b0;
	field_0xbf4 = &field_0x11d4;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x11f8;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
	field_0x740 = aObject;
	// HYPOTHESIS: the object's class is not known; three ints at +0x478, +0x490 and +0x47c.
	field_0x17f8 = *(long *)((char *)aObject + 0x478);
	field_0x1814 = *(long *)((char *)field_0x740 + 0x490);
	field_0x1830 = *(long *)((char *)field_0x740 + 0x47c);
}

// FUNCTION: STARFLEETOP 0x004a38ee
void tActualPlayer::vfunction16(void *aObject)
{
	field_0xbec = &field_0x10fc;
	field_0xbf0 = &field_0x1120;
	field_0xbf4 = &field_0x1144;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x1168;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
	field_0x744 = aObject;
	// HYPOTHESIS: the object's class is not known; three ints at +0x478, +0x494 and +0x47c.
	field_0x17f8 = *(long *)((char *)aObject + 0x478);
	field_0x1814 = *(long *)((char *)field_0x744 + 0x494);
	field_0x1830 = *(long *)((char *)field_0x744 + 0x47c);
}

// FUNCTION: STARFLEETOP 0x004a39c5
void tActualPlayer::vfunction14(void *aObject)
{
	field_0xbec = &field_0x106c;
	field_0xbf0 = &field_0x1090;
	field_0xbf4 = &field_0x10b4;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x10d8;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3a43
void tActualPlayer::vfunction17(void *aObject)
{
	field_0x1220 = 0;
	field_0x123c = 0;
	field_0xbe8 = aObject;
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
	field_0xc18 = fn_004a6f3d(field_0xbe8);
	field_0x121c = aObject;
	if (aObject != 0)
	{
		field_0x1220 = (long)((fn_004a2e75_Object *)aObject)->fn_004e171a();
		field_0x123c = ((fn_004a2e75_Object *)field_0x121c)->fn_004e1a60();
	}
}

// FUNCTION: STARFLEETOP 0x004a3afc
void tActualPlayer::vfunction18(void *aObject)
{
	field_0xbec = &field_0x12f8;
	field_0xbf0 = &field_0x131c;
	field_0xbf4 = &field_0x1340;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x1364;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3b7a
void tActualPlayer::vfunction19(void *aObject)
{
	field_0xbec = &field_0x1388;
	field_0xbf0 = &field_0x13ac;
	field_0xbf4 = &field_0x13d0;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x13f4;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3bf8
void tActualPlayer::vfunction20(void *aObject)
{
	field_0xbec = &field_0x1418;
	field_0xbf0 = &field_0x143c;
	field_0xbf4 = &field_0x1460;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x1484;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3c76
void tActualPlayer::vfunction21(void *aObject)
{
	field_0xbec = &field_0x14a8;
	field_0xbf0 = &field_0x14cc;
	field_0xbf4 = &field_0x14f0;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x1514;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3cf4
void tActualPlayer::vfunction22(void *aObject)
{
	field_0xbec = &field_0x1538;
	field_0xbf0 = &field_0x155c;
	field_0xbf4 = &field_0x1580;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x15a4;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3d72
void tActualPlayer::vfunction23(void *aObject)
{
	field_0xbec = &field_0x15c8;
	field_0xbf0 = &field_0x15ec;
	field_0xbf4 = &field_0x1610;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x1634;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3df0
void tActualPlayer::vfunction24(void *aObject)
{
	field_0xbec = &field_0x1658;
	field_0xbf0 = &field_0x167c;
	field_0xbf4 = &field_0x16a0;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x16c4;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

// FUNCTION: STARFLEETOP 0x004a3e6e
void tActualPlayer::vfunction25(void *aObject)
{
	field_0xbec = &field_0x16e8;
	field_0xbf0 = &field_0x170c;
	field_0xbf4 = &field_0x1730;
	field_0xbe8 = aObject;
	field_0xbf8 = &field_0x1754;
	field_0xc18 = fn_004a6f3d(aObject);
	field_0xbfc = ((fn_004a2e75_Object *)aObject)->vfunction129();
}

extern tEntityMgr g_008e1060;
// HYPOTHESIS: for each of the 72 values a weapon's slot 128 returns (its arc), the directions it
// covers, one bit each.
extern const unsigned short g_007a0cb8[72];
long fn_004d33a8( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x004a3eec
void tActualPlayer::vfunction26()
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		if (ship != m28 || ship->fID != field_0x2c)
			fn_004a20ad(ship);

		tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(((tEntity *)m28)->vfunction12());
		if (target != field_0x30)
		{
			tSensorGroupSystem *sensors;
			field_0x30 = target;
			if (target && (sensors = (tSensorGroupSystem *)((tShipSystems *)target->field_ad4)->vfunction85()) != 0)
			{
				field_0x6a8.fn_004a68e2(&sensors->field_8c);
				field_0x6b4.fn_004a68e2(&sensors->field_b0);
			}
			else
			{
				field_0x6a8.fn_004a68e2(&field_0x18bc);
				field_0x6b4.fn_004a68e2(&field_0x18bc);
			}
		}

		float power = 0.0f;
		tIndividualShipSystem *engines = (tIndividualShipSystem *)((tShipSystems *)ship->field_ad4)->vfunction90();
		if (engines)
			power = (float)(engines->vfunction58() >> 7);
		field_0x6f0.vfunction4(power);
		field_0x6cc.vfunction4(1.0f);

		tIndividualShipSystem *cloak = (tIndividualShipSystem *)((tShipSystems *)ship->field_ad4)->vfunction96();
		if (cloak)
		{
			if (cloak->vfunction64())
			{
				field_0x714 = 1;
				field_0x6f0.vfunction3(power);
			}
			else
			{
				field_0x714 = 0;
				field_0x6f0.vfunction3(0.0f);
			}
		}
		else
			field_0x714 = 3;

		tEngineeringOfficerSystem *engineering = (tEngineeringOfficerSystem *)((tShipSystems *)ship->field_ad4)->vfunction77();
		if (engineering && engineering->fn_0043b7e8())
			field_0x52c = 1;
		else
			field_0x52c = 0;

		tDamageControlSystem *control = (tDamageControlSystem *)((tShipSystems *)ship->field_ad4)->vfunction71();
		if (control)
		{
			float level = control->fn_00438f3f();
			field_0x1ff8.vfunction3(level);
		}

		tShuttleBaySystem *bay = (tShuttleBaySystem *)((tShipSystems *)ship->field_ad4)->vfunction89();
		if (bay)
		{
			tMinMaxFloat *value = &bay->field_3b8;
			field_0x6cc.vfunction3((value->m18 - value->m20) / (value->m1c - value->m20));
		}
		else
			field_0x6cc.vfunction3(0.0f);

		if (field_0xbe8)
		{
			if (((fn_004a7639_Object *)field_0xbe8)->m136)
			{
				if (field_0xbe8 == field_0x73c)
				{
					field_0x1788 = ((tDroneRack *)field_0x73c)->field_47c.m00 - gValue_0083bb28;
					field_0x17a4 = ((tDroneRack *)field_0x73c)->field_480.m00 - gValue_0083bb28;
					float time = ((tDroneRack *)field_0x73c)->field_4b4;
					float left = ((tDroneRack *)field_0x73c)->field_484[0];
					field_0xe74.vfunction3((time - left) / time);
					time = ((tDroneRack *)field_0x73c)->field_4b4;
					left = ((tDroneRack *)field_0x73c)->field_484[1];
					field_0xe98.vfunction3((time - left) / time);
					time = ((tDroneRack *)field_0x73c)->field_4b4;
					left = ((tDroneRack *)field_0x73c)->field_484[2];
					field_0xebc.vfunction3((time - left) / time);
					time = ((tDroneRack *)field_0x73c)->field_4b4;
					left = ((tDroneRack *)field_0x73c)->field_484[3];
					field_0xee0.vfunction3((time - left) / time);
				}
				else if (field_0xbe8 == field_0x740)
				{
					field_0x17f8 = ((tAntiDroneRack *)field_0x740)->field_478;
					field_0x1814 = ((tAntiDroneRack *)field_0x740)->field_490;
					field_0x1830 = ((tAntiDroneRack *)field_0x740)->field_47c;
					float charge = ((tAntiDroneRack *)field_0x740)->vfunction79();
					field_0x118c.vfunction3(charge);
				}
				else if (field_0xbe8 == field_0x744)
				{
					// HYPOTHESIS: a tPlasmaDRackTube, by the three ints; its header has two of them as bytes.
					field_0x184c = *(long *)((char *)field_0x744 + 0x478);
					field_0x1868 = ((tPlasmaDRackTube *)field_0x744)->field_494;
					field_0x1884 = *(long *)((char *)field_0x744 + 0x47c);
					float charge = ((tPlasmaDRackTube *)field_0x744)->vfunction79();
					field_0x10fc.vfunction3(charge);
				}
				else if (field_0xbe8 == field_0x121c)
				{
					field_0x1220 = (long)((fn_004a2e75_Object *)field_0x121c)->fn_004e171a();
					field_0x123c = ((fn_004a2e75_Object *)field_0x121c)->fn_004e1a60();
				}
				else
				{
					float full = ((fn_004a7639_Object *)field_0xbe8)->m38;
					if (field_0xbec)
					{
						field_0xbec->vfunction4(full);
						float charge = ((fn_004a7639_Object *)field_0xbe8)->vfunction79();
						field_0xbec->vfunction3(charge);
					}
					if (field_0xbf0)
					{
						field_0xbf0->vfunction4(full);
						float charge = ((fn_004a7639_Object *)field_0xbe8)->vfunction109();
						field_0xbf0->vfunction3(charge);
					}
					if (field_0xbf4)
					{
						field_0xbf4->vfunction4(full);
						float charge = ((fn_004a7639_Object *)field_0xbe8)->vfunction110();
						field_0xbf4->vfunction3(charge);
					}
					if (field_0xbf8)
					{
						field_0xbf8->vfunction4(full);
						float charge = ((fn_004a7639_Object *)field_0xbe8)->vfunction111();
						field_0xbf8->vfunction3(charge);
					}
					field_0xc18 = fn_004a6f3d(field_0xbe8);
				}
			}
			else
				fn_0048f689(0);
		}
		else if (field_0xbec)
		{
			// Several weapons are shown together: add up the ones that are selected and work.
			fn_004a7639_Object **weapons = (fn_004a7639_Object **)((tShipSystems *)ship->field_ad4)->vfunction58();
			long first = -1;	// the one selected weapon, or 25 when there are more
			float full = 0.0f;
			bool phasers = false;
			long arcs = 0;
			float charge = 0.0f;
			float phaserFull = 0.0f;
			for (int i = 0; i < 25; i++)
			{
				if (weapons[i] && weapons[i]->m136)
				{
					if (first == -1)
						first = i;
					else
						first = 25;
					if (weapons[i]->vfunction64())
					{
						arcs |= g_007a0cb8[weapons[i]->vfunction129()];
						if (weapons[i]->isKind8ToE())
						{
							float weaponFull = weapons[i]->m38;
							phaserFull += weaponFull;
							phasers = true;
						}
						else
						{
							float weaponFull = weapons[i]->m38;
							full += weaponFull;
							charge += weapons[i]->vfunction79();
						}
					}
				}
			}
			if (phasers)
			{
				full += phaserFull;
				float capacitor = ((tShipSystems *)ship->field_ad4)->vfunction122();
				if (capacitor > phaserFull)
					capacitor = phaserFull;
				charge += capacitor;
			}
			field_0xbec->vfunction4(full);
			field_0xbec->vfunction3(charge);
			if (first != 25)
			{
				if (first == -1)
				{
					fn_0048f689(0);
					field_0xbec = 0;
					field_0xbe8 = 0;
				}
				else
					fn_0048f689(weapons[first]);
			}
			else
			{
				for (int arc = 0; arc < 72; arc++)
				{
					if (arcs == g_007a0cb8[arc])
					{
						field_0xbfc = arc;
						arc = 72;
					}
				}
			}
		}

		tTractorSystem *tractor = (tTractorSystem *)((tShipSystems *)ship->field_ad4)->vfunction76();
		if (tractor)
		{
			bool on = tractor->vfunction64();
			if (on != field_0x1778)
			{
				if (on)
					fn_004d33a8(0x100ce, 1);
				else
					fn_004d33a8(0x100ce, 0);
				field_0x1778 = on;
			}
		}

		tScienceOfficerSystem *science = (tScienceOfficerSystem *)((tShipSystems *)ship->field_ad4)->vfunction83();
		if (science)
		{
			float level = science->fn_0043c955();
			field_0x7bc.vfunction3(level);
		}

		tTransporterSystem *transporters = (tTransporterSystem *)((tShipSystems *)ship->field_ad4)->vfunction88();
		if (transporters)
		{
			for (int j = 0; j < 6; j++)
				field_0x804[j].fn_004a6c14(transporters->dc_GetTransporterStatus(j));
		}

		fn_004a9803_Object *marines = (fn_004a9803_Object *)((tShipSystems *)ship->field_ad4)->vfunction84();
		if (marines)
			field_0x17dc = marines->fn_004380e2(1);
	}
	else
		vfunction27();
}
