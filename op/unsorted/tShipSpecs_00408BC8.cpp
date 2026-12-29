// Unit:      unsorted/tShipSpecs_00408BC8.cpp
// Functions: 0x00408bc8 to 0x00408ff5, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include <string.h>
#include <string>

#include "unsorted/tShipSpecs.h"
#include "unsorted/fn_004079c2_Obj.h"

void fn_007364c0(char *aDest, const char *aSource);

void fn_0040e689(tSFCStream& buf);
void fn_0040e691(tSFCStream& buf);
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb35(float* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ecc4(int n, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ecfd(char* text, tSFCStream& buf, unsigned char flags);
void fn_0040ed22(tSFCStream& buf, unsigned char flags);

// Copies a specification, all but the fields from m_654 to m_668, and returns this one.
// HYPOTHESIS: the source is a ship spec; the class in the signature is a placeholder.
// MATCH-ONLY: a macro, because a local reference to the source swaps operands in the last loop.
#define OTHER (*(const tShipSpecs *)source)
// FUNCTION: STARFLEETOP 0x00408bc8
tShipSpecs *tShipSpecs::fn_00408bc8( fn_004082c3_Source *source )
{

	m_0c = OTHER.m_0c;
	m_10 = OTHER.m_10;
	fn_007364c0(m_14, OTHER.m_14);
	m_34 = OTHER.m_34;
	fn_007364c0(m_38, OTHER.m_38);
	fn_007364c0(m_138, OTHER.m_138);
	fn_007364c0(m_238, OTHER.m_238);
	fn_007364c0(m_338, OTHER.m_338);
	m_378 = OTHER.m_378;
	m_388 = OTHER.m_388;
	m_38c = OTHER.m_38c;
	m_390 = OTHER.m_390;
	m_37c = OTHER.m_37c;
	m_380 = OTHER.m_380;
	m_384 = OTHER.m_384;
	m_394 = OTHER.m_394;
	m_398 = OTHER.m_398;
	m_39c = OTHER.m_39c;
	m_3a0 = OTHER.m_3a0;
	m_3a4 = OTHER.m_3a4;
	m_3a8 = OTHER.m_3a8;
	m_3c4 = OTHER.m_3c4;
	for (int i = 0; i < 6; i++)
		m_3ac[i] = OTHER.m_3ac[i];
	for (int j = 0; j < 25; j++)
	{
		const fn_00401862_entry &from = OTHER.m_3c8[j];
		fn_00401862_entry &to = m_3c8[j];
		to.m00 = from.m00;
		to.m04 = from.m04;
		to.m08 = from.m08;
		to.m0c = from.m0c;
	}
	m_558 = OTHER.m_558;
	m_55c = OTHER.m_55c;
	m_560 = OTHER.m_560;
	m_564 = OTHER.m_564;
	m_568 = OTHER.m_568;
	m_56c = OTHER.m_56c;
	m_570 = OTHER.m_570;
	m_574 = OTHER.m_574;
	m_578 = OTHER.m_578;
	m_57c = OTHER.m_57c;
	m_580 = OTHER.m_580;
	m_584 = OTHER.m_584;
	m_588 = OTHER.m_588;
	m_58c = OTHER.m_58c;
	m_590 = OTHER.m_590;
	m_594 = OTHER.m_594;
	m_598 = OTHER.m_598;
	m_59c = OTHER.m_59c;
	m_5a0 = OTHER.m_5a0;
	for (i = 0; i < 4; i++)
	{
		m_5a4[i] = OTHER.m_5a4[i];
		m_66c[i] = OTHER.m_66c[i];
	}
	m_5b4 = OTHER.m_5b4;
	m_5b8 = OTHER.m_5b8;
	m_5bc = OTHER.m_5bc;
	m_5c0 = OTHER.m_5c0;
	m_5c4 = OTHER.m_5c4;
	m_5c8 = OTHER.m_5c8;
	m_5cc = OTHER.m_5cc;
	m_5d0 = OTHER.m_5d0;
	m_5d4 = OTHER.m_5d4;
	m_5d8 = OTHER.m_5d8;
	m_5dc = OTHER.m_5dc;
	m_5e0 = OTHER.m_5e0;
	m_5e4 = OTHER.m_5e4;
	m_5e8 = OTHER.m_5e8;
	m_5ec = OTHER.m_5ec;
	m_5f0 = OTHER.m_5f0;
	m_5f4 = OTHER.m_5f4;
	m_5f8 = OTHER.m_5f8;
	m_5fc = OTHER.m_5fc;
	m_600 = OTHER.m_600;
	m_604 = OTHER.m_604;
	m_608 = OTHER.m_608;
	m_60c = OTHER.m_60c;
	m_610 = OTHER.m_610;
	m_614 = OTHER.m_614;
	m_618 = OTHER.m_618;
	m_61c = OTHER.m_61c;
	m_620 = OTHER.m_620;
	m_624 = OTHER.m_624;
	m_628 = OTHER.m_628;
	m_62c = OTHER.m_62c;
	fn_007364c0(m_630, OTHER.m_630);
	m_650 = OTHER.m_650;
	return this;
}
#undef OTHER

// Reads or writes the whole specification, by the mode in a2.
// FUNCTION: STARFLEETOP 0x00408ff5
void tShipSpecs::fn_00408ff5(tSFCStream *aStream, int a2)
{
	int i;

	fn_0040ed22(*aStream, a2);
	fn_0040ecfd("Ship Spec:", *aStream, a2);
	fn_0040e689(*aStream);
	fn_0040ec85(4, &m_0c, *aStream, a2, "fRaceType");
	fn_0040ec85(4, &m_10, *aStream, a2, "fHullType");
	fn_0040ecc4((int)m_14, *aStream, a2, "fClassName");
	fn_0040ec85(4, &m_34, *aStream, a2, "fClassType");
	fn_0040ecc4((int)m_38, *aStream, a2, "fGeometryFileName");
	fn_0040ecc4((int)m_138, *aStream, a2, "fUIName");
	fn_0040ecc4((int)m_238, *aStream, a2, "fFullName");
	fn_0040ecc4((int)m_338, *aStream, a2, "fRefits");
	fn_0040ec85(4, &m_378, *aStream, a2, "fSpecialRole");
	fn_0040e9df(&m_388, *aStream, a2, "fHET");
	fn_0040e9df(&m_38c, *aStream, a2, "fHETBreakDown");
	fn_0040e9df(&m_390, *aStream, a2, "fStealth");
	fn_0040e9df(&m_37c, *aStream, a2, "fSizeClass");
	fn_0040ec85(4, &m_380, *aStream, a2, "fTurnMode");
	fn_0040eb35(&m_384, *aStream, a2, "fMoveCost");
	fn_0040e9df(&m_394, *aStream, a2, "fRegularCrew");
	fn_0040e9df(&m_398, *aStream, a2, "fBoardingPartiesBase");
	fn_0040e9df(&m_39c, *aStream, a2, "fBoardingPartiesMax");
	fn_0040e9df(&m_3a0, *aStream, a2, "fDeckCrews");
	fn_0040e9df(&m_3a4, *aStream, a2, "fTotalCrew");
	fn_0040e9df(&m_3a8, *aStream, a2, "fMinCrew");
	for (i = 0; i < 6; i++)
		fn_0040e9df(&m_3ac[i], *aStream, a2, "fShield[i]");
	fn_0040e9df(&m_3c4, *aStream, a2, "fCloakCost");
	for (i = 0; i < 25; i++)
	{
		char title[16];
		sprintf(title, "weapon %ld:", i);
		fn_0040ecfd(title, *aStream, a2);
		fn_0040e689(*aStream);
		((fn_004079c2_Obj *)&m_3c8[i])->fn_004079c2(*aStream, a2);
		fn_0040e691(*aStream);
	}
	fn_0040e9df(&m_558, *aStream, a2, "fProbes");
	fn_0040e9df(&m_55c, *aStream, a2, "fTBombBase");
	fn_0040e9df(&m_560, *aStream, a2, "fTBombMax");
	fn_0040e9df(&m_564, *aStream, a2, "fNuclearMineBase");
	fn_0040e9df(&m_568, *aStream, a2, "fNuclearMineMax");
	fn_0040e9df(&m_56c, *aStream, a2, "fDroneRackB");
	fn_0040e9df(&m_570, *aStream, a2, "fADD_6");
	fn_0040e9df(&m_574, *aStream, a2, "fADD_12");
	fn_0040e9df(&m_578, *aStream, a2, "fShuttleSize");
	fn_0040e9df(&m_57c, *aStream, a2, "fShuttleLaunchRate");
	fn_0040e9df(&m_580, *aStream, a2, "fShuttlesGenBase");
	fn_0040e9df(&m_584, *aStream, a2, "fShuttlesGenMax");
	fn_0040e9df(&m_588, *aStream, a2, "fShuttlesSPBase");
	fn_0040e9df(&m_58c, *aStream, a2, "fShuttlesSPMax ");
	fn_0040e9df(&m_590, *aStream, a2, "fShuttlesSuBase");
	fn_0040e9df(&m_594, *aStream, a2, "fShuttlesSuMax ");
	fn_0040e9df(&m_598, *aStream, a2, "fShuttlesWWBase");
	fn_0040e9df(&m_59c, *aStream, a2, "fShuttlesWWMax ");
	fn_0040e9df(&m_5a0, *aStream, a2, "fReplShuttles");
	for (i = 0; i < 4; i++)
	{
		char label[256];
		char type[256];
		sprintf(label, "fFighterBay %ld:", i);
		fn_0040e9df(&m_5a4[i], *aStream, a2, label);
		sprintf(label, "fFighterType %ld:", i);
		fn_007364c0(type, m_66c[i].c_str());
		fn_0040ecc4((int)type, *aStream, a2, label);
		m_66c[i].assign(type, strlen(type));
	}
	fn_0040e9df(&m_5b4, *aStream, a2, "fArmor");
	fn_0040e9df(&m_5b8, *aStream, a2, "fForwardHull");
	fn_0040e9df(&m_5bc, *aStream, a2, "fCenterHull");
	fn_0040e9df(&m_5c0, *aStream, a2, "fAftHull");
	fn_0040e9df(&m_5c4, *aStream, a2, "fCargo");
	fn_0040e9df(&m_5c8, *aStream, a2, "fBarracks");
	fn_0040e9df(&m_5cc, *aStream, a2, "fRepair");
	fn_0040e9df(&m_5d0, *aStream, a2, "fLeftWarp");
	fn_0040e9df(&m_5d4, *aStream, a2, "fRightWarp");
	fn_0040e9df(&m_5d8, *aStream, a2, "fCenterWarp");
	fn_0040e9df((long *)&m_5dc, *aStream, a2, "fBPV");
	fn_0040e9df(&m_5e0, *aStream, a2, "fFirstYearAvailable");
	fn_0040e9df(&m_5e4, *aStream, a2, "fLastYearAvailable");
	fn_0040e9df(&m_5e8, *aStream, a2, "fImpulse");
	fn_0040e9df(&m_5ec, *aStream, a2, "fAPR");
	fn_0040e9df(&m_5f0, *aStream, a2, "fBattery");
	fn_0040e9df(&m_5f4, *aStream, a2, "fBridge");
	fn_0040e9df(&m_5f8, *aStream, a2, "fSecurity");
	fn_0040e9df(&m_5fc, *aStream, a2, "fLab");
	fn_0040e9df(&m_600, *aStream, a2, "fTransporters");
	fn_0040e9df(&m_604, *aStream, a2, "fTractors");
	fn_0040e9df(&m_608, *aStream, a2, "fMechTractors");
	fn_0040e9df(&m_60c, *aStream, a2, "fSpecialSensors");
	fn_0040e9df(&m_610, *aStream, a2, "fSensors");
	fn_0040e9df(&m_614, *aStream, a2, "fScanners");
	fn_0040e9df(&m_618, *aStream, a2, "fDroneControl");
	fn_0040e9df(&m_61c, *aStream, a2, "fExplosionStrength");
	fn_0040e9df(&m_620, *aStream, a2, "fAcceration");
	fn_0040e9df(&m_624, *aStream, a2, "fDamageControl");
	fn_0040e9df(&m_628, *aStream, a2, "fExtraDamage");
	fn_0040eb35(&m_62c, *aStream, a2, "fShipCost");
	fn_0040ecc4((int)m_630, *aStream, a2, "fRefitBaseClass");
	fn_0040e9df(&m_650, *aStream, a2, "fRefitCost");
	fn_0040e9df(&m_654, *aStream, a2, "fFighterHitPoints");
	fn_0040e9df(&m_658, *aStream, a2, "fNumberOfShuttleBaysUsed");
	fn_0040e9df(&m_65c, *aStream, a2, "fNumberOfShuttleBaysUsed");
	fn_0040e9df(&m_660, *aStream, a2, "fMaxEccm");
	fn_0040e9df(&m_664, *aStream, a2, "fMaxEcm");
	fn_0040e9df(&m_668, *aStream, a2, "fMaxSpeed");
	fn_0040e691(*aStream);
}
