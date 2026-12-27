// Unit:      unsorted/fn_00408BC8.cpp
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
