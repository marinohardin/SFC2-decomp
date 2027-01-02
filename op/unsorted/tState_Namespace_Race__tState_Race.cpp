// Unit:      unsorted/tState_Namespace_Race__tState_Race.cpp
// Functions: 0x00479486 to 0x00479a75, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_0047da06_slots.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/s_00844ed0_entry.h"
#include "unsorted/tApplication.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_Tactical.h"

extern char *g_0084999c;	// HYPOTHESIS: the state's name
extern const char *g_00849984;	// HYPOTHESIS: the name of a state, "SingleCampaignSelector"

// HYPOTHESIS: the names of five races' settings; their text is not recovered.
extern const char g_0083e6fc[];
extern const char g_0083e65c[];
extern const char g_0083e658[];
extern const char g_00849a00[];
extern const char g_008499f8[];

// HYPOTHESIS: the names of the state's controls.
extern s_00844ed0_entry g_0084994c[7];
// HYPOTHESIS: the same table from its first pointer on: each control's name and its group.
extern s_00844ed0_entry g_00849948[7];

extern char g_0096ecf8[];
char __fastcall fn_00529741(char *data);
char __fastcall fn_0052974e(char *data);
char fn_0046a713();
void fn_004be81f(int arg);

// HYPOTHESIS: derives from tGameState, as the other states do; members are not recovered, and
// only what the unit's claimed functions need is declared.
namespace tState_Namespace_Race { class tState_Race : public tGameState
{
public:
	tState_Race();
	// No destructor declared: the original's (0x004799f9) stores no vtable of this class, as
	// only VC6's implicit one does.
	virtual bool vfunction2();	// slot 1
	virtual void vfunction3();	// slot 2
	virtual bool vfunction4();	// slot 3
	virtual char *vfunction13();	// slot 12
	// HYPOTHESIS: members, as the calls pass this in ecx.
	void fn_0047948c();
	void fn_00479525();

	char m_0c[4];
	// HYPOTHESIS: one flag for each race, read from the "Races" settings.
	char m_10;
	char m_11;
	char m_12;
	char m_13;
	char m_14;
	char m_15;
	char m_16;
	char m_17;
	char m_18;
	char m_19;
	char m_1a;
	char m_1b;
	char m_1c;
	bool m_1d;	// HYPOTHESIS: true while the exit confirmation is open.
	// The constructor installs the tValue<long> vtable (0x0079955c) at +0x20.
	tValue<long> m_20;	// HYPOTHESIS: the race chosen, 1 to 8
};

}

// FUNCTION: STARFLEETOP 0x00479486
char *tState_Namespace_Race::tState_Race::vfunction13()
{
	return g_0084999c;
}

// FUNCTION: STARFLEETOP 0x0047948c
void tState_Namespace_Race::tState_Race::fn_0047948c()
{
	for (int i = 0; i < 7; i++)
		fn_004d35e3(g_00849948[i].name, g_00849948[i].group, 0);
	fn_004d35ac(new tValueI<tString>, "VersionString");
	fn_004d35ac(&m_20, "RaceLogo");
	fn_004d35ac(&m_20, "RacePortrait");
}

// FUNCTION: STARFLEETOP 0x00479525
void tState_Namespace_Race::tState_Race::fn_00479525()
{
	for (int i = 0; i < 7; i++)
		fn_004d35fa(g_0084994c[i].name);
	delete fn_004d35bf("VersionString", false);
	fn_004d35bf("RaceLogo", false);
	fn_004d35bf("RacePortrait", false);
}

// FUNCTION: STARFLEETOP 0x00479574
bool tState_Namespace_Race::tState_Race::vfunction2()
{
	m_1d = false;
	fn_0047948c();
	// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
	((tCRandomSequence *)g_0090be9c)->mSetSeed((int32u)g_00c7c120.mGetTick());
	g_00898c24->vfunction9("arrow");
	fn_004d31ed(vfunction13(), 1, 0, 640, 480);
	m_10 = g_p008cc580->vfunction5("Races", "Zinti", 1);
	m_11 = g_p008cc580->vfunction5("Races", "Tholian", 1);
	m_12 = g_p008cc580->vfunction5("Races", g_0083e6fc, 1);
	m_13 = g_p008cc580->vfunction5("Races", g_0083e65c, 1);
	m_14 = g_p008cc580->vfunction5("Races", g_0083e658, 1);
	m_15 = g_p008cc580->vfunction5("Races", "Jindarian", 1);
	m_16 = g_p008cc580->vfunction5("Races", "Orions", 1);
	m_17 = g_p008cc580->vfunction5("Races", g_00849a00, 1);
	m_18 = g_p008cc580->vfunction5("Races", "Klingons", 1);
	m_19 = g_p008cc580->vfunction5("Races", "Hydrans", 1);
	m_1a = g_p008cc580->vfunction5("Races", "Lyrans", 1);
	m_1b = g_p008cc580->vfunction5("Races", g_008499f8, 1);
	m_1c = g_p008cc580->vfunction5("Races", "Gorns", 1);
	tString version(gObject_0090b730.fn_0060ca77());
	fn_004d3179("VersionString", version);
	if (fn_00529741(g_0096ecf8))
		fn_0052974e(g_0096ecf8);
	m_20 = 1;
	return true;
}

// FUNCTION: STARFLEETOP 0x0047975f
bool tState_Namespace_Race::tState_Race::vfunction4()
{
	fn_00479525();
	if (m_20 != 0)
		reinterpret_cast<fn_0047da06_slots *>(gObject_0092deb4)->vfunction38(m_20 - 1);
	fn_004be81f(gObject_0092deb4->vfunction39());
	switch (gObject_0092deb4->vfunction39())
	{
	case 0:
	case 16:
		g_00898c24->vfunction9("starrow");
		break;
	case 1:
		g_00898c24->vfunction9("dktagh");
		break;
	case 2:
		g_00898c24->vfunction9("rom3");
		break;
	case 3:
		g_00898c24->vfunction9("lyran");
		break;
	case 4:
		g_00898c24->vfunction9("hydran");
		break;
	case 5:
		g_00898c24->vfunction9("gorn");
		break;
	case 6:
		g_00898c24->vfunction9("isc");
		break;
	case 7:
		g_00898c24->vfunction9("mirak");
		break;
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		g_00898c24->vfunction9("orion");
		break;
	default:
		g_00898c24->vfunction9("starrow");
		break;
	}
	fn_004d32c4(vfunction13());
	return true;
}

// FUNCTION: STARFLEETOP 0x00479867
void tState_Namespace_Race::tState_Race::vfunction3()
{
	c_0046aa10_message msg;

	while (fn_0046aa10(&msg))
	{
		if (m_1d)
		{
			switch (msg.id)
			{
			case 0x10007:
				m_1d = false;
				fn_004d32c4("CC_A3_ExitGame");
				break;
			case 0x10006:
				{
					static tObject_0040ce21 marker("I gave up!");
					fn_004d32c4("CC_A3_ExitGame");
					fn_00469e0c("Upsell");
				}
				return;
			}
			continue;
		}
		switch (msg.id)
		{
		case 0x10005:
			fn_00469e0c(g_00849984);
			break;
		case 0x10000:
			m_20 = m_20 + 1;
			if (m_20 > 8)
				m_20 = 1;
			reinterpret_cast<fn_0047da06_slots *>(gObject_0092deb4)->vfunction38(m_20 - 1);
			break;
		case 0x10001:
			m_20 = m_20 - 1;
			if (m_20 <= 0)
				m_20 = 8;
			reinterpret_cast<fn_0047da06_slots *>(gObject_0092deb4)->vfunction38(m_20 - 1);
			break;
		case 0x104:
			fn_0046a713();
			break;
		case 0x102:
		case 0x10004:
			fn_004d31ed("CC_A3_ExitGame", 0, 0, 640, 480);
			m_1d = true;
			break;
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004799ce _$E3

// FUNCTION: STARFLEETOP 0x004799ef
// FUNCTION: STARFLEETOP 0x004799e3
// FUNCTION: STARFLEETOP 0x004799d9
tState_Namespace_Race::tState_Race g_00910d18;

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004799f9 ??1tState_Race@tState_Namespace_Race@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00479a34
tState_Namespace_Race::tState_Race::tState_Race() : tGameState()
{
}

// FUNCTION: STARFLEETOP 0x00479a75 ??_GtState_Race@tState_Namespace_Race@@UAEPAXI@Z
