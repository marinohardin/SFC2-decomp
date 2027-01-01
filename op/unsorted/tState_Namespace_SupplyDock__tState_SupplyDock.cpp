// Unit:      unsorted/tState_Namespace_SupplyDock__tState_SupplyDock.cpp
// Functions: 0x00484ca1 to 0x00485658, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0048589c_Lock.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_00487f9d_owner.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tStoresState.h"
#include "unsorted/tSupplyDockShipInfo.h"
#include "unsorted/tApplication.h"
#include "unsorted/c_00447bbb.h"
#include "unsorted/c_004280f1.h"
#include "unsorted/tShip.h"
#include "Tiger/tvectormath.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004848d9
void fn_004848d9()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x00915740; its name is not known.
// FUNCTION: STARFLEETOP 0x004848ea
tMatrix g_00915740;

// HYPOTHESIS: declared free, as the symbol table has it; 0x00485137 loads the state into ecx
// before the call, so the original's is a member.
void fn_0048575c();
// MATCH-ONLY: the type that hands the free declaration its object in ecx.
typedef void (__fastcall *fn_0048575c_WithThis)( void * );

// HYPOTHESIS: 0x00485137 stores one cost per owned ship; the multiplayer state adds up six.
extern int g_00915724[6];

long fn_004d33a8( long arg1, long arg2 );
char fn_0046a713();

void fn_005d80e0( void * );
// MATCH-ONLY: the callee takes the object in ecx and nothing on the stack, as tFx_Base calls it.
typedef void (*fn_005d80e0_NoArg)();

#include "unsorted/tState_SupplyDock.h"
#include "unsorted/fn_004023bb_Object.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00452a47_owner.h"
#include "unsorted/c_00546027.h"
#include "unsorted/tObject_0090b730.h"

#include "unsorted/fn_0060810e_entry.h"
fn_0060810e_entry *fn_00607dce();
long __fastcall fn_005c7fb3(char *param_1);
extern fn_004023bb_Object g_008930f8;
extern fn_0040a621_List g_008949a0;




// HYPOTHESIS: control names in writable data: "SpacedockRadio", "Reset", one whose text is not
// recovered, and "Spacedock_Total_Cost".
extern char g_0084bb04[];
extern char g_0084bafc[];
extern char g_0084baf4[];
extern char g_0084badc[];
// HYPOTHESIS: the names of the ships' radio group, of three ship buttons and of three repair
// buttons; they are variables, so VC6 fills the table below at startup. The strings are those the
// supply dock panel gives the same ids; the original's variable names are not known.
const char* g_0084b5a4 = "MetaSpacedockRadio";
const char* g_0084b5b4[3] = { "RC_Ship_1", "RC_Ship_2", "RC_Ship_3" };
const char* g_0084b5c0[3] = { "SD_Repair_Ship_1", "SD_Repair_Ship_2", "SD_Repair_Ship_3" };

// MATCH-ONLY: the manifest reads a global's definition only on one line and without braces.
// HYPOTHESIS: the first id is static data, which the initializer does not store; 0x11003 is the
// id 0x00484da0 sets after it shows the group.
#define SUPPLY_DOCK_ENTRIES \
{ \
	{ 0x11003, g_0084b5a4 }, \
	{ 0x11004, g_0084b5b4[0] }, { 0x11005, g_0084b5b4[1] }, { 0x11006, g_0084b5b4[2] }, \
	{ 0x1100a, g_0084b5c0[0] }, { 0x1100b, g_0084b5c0[1] }, { 0x1100c, g_0084b5c0[2] }, \
	{ 0x11010, "Admin_Current2" }, { 0x11011, "Admin_Max" }, \
	{ 0x11012, "Admin_Item_Cost" }, { 0x11013, "Admin_Total_Cost" }, \
	{ 0x11023, "FighterType1" }, { 0x11024, "FighterType2" }, \
	{ 0x11025, "FighterType3" }, { 0x11026, "FighterType4" }, \
	{ 0x11017, "Fighter_Current_1" }, { 0x11018, "Fighter_Current_2" }, \
	{ 0x11019, "Fighter_Current_3" }, { 0x1101a, "Fighter_Current_4" }, \
	{ 0x1101b, "Fighter_Cost_1" }, { 0x1101c, "Fighter_Cost_2" }, \
	{ 0x1101d, "Fighter_Cost_3" }, { 0x1101e, "Fighter_Cost_4" }, \
	{ 0x1101f, "Fighter_Total_1" }, { 0x11020, "Fighter_Total_2" }, \
	{ 0x11021, "Fighter_Total_3" }, { 0x11022, "Fighter_Total_4" }, \
	{ 0x11037, "Missiles_Current" }, { 0x11038, "Missiles_Max" }, \
	{ 0x11039, "Missiles_Item_Cost" }, { 0x1103a, "MissilesTotal_Cost" }, \
	{ 0x11043, "Missile_Type" }, { 0x11044, "Missile_Speed" }, { 0x11045, "Missile_Reloads" }, \
	{ 0x11046, "Marines_Current" }, { 0x11047, "Marines_Max" }, \
	{ 0x11048, "Marines_Item_Cost" }, { 0x11049, "MarinesTotal_Cost" }, \
	{ 0x1104c, "Mines_Current" }, { 0x1104d, "mines_Max" }, \
	{ 0x1104e, "Mines_Item_Cost" }, { 0x1104f, "MinesTotal_Cost" }, \
	{ 0x11052, "Parts_Current" }, { 0x11053, "Parts_Max" }, \
	{ 0x11054, "Parts_Item_Cost" }, { 0x11055, "PartsTotal_Cost" }, \
	{ 0x7fffffff, 0 } \
}

// HYPOTHESIS: the screen's table of widget ids and names; the original's name is not known.
// FUNCTION: STARFLEETOP 0x00484901
fn_0060810e_entry g_0084b5d8[] = SUPPLY_DOCK_ENTRIES;
// HYPOTHESIS: a name pointer near g_00878970, handed to fn_004d3551 with the panel's name.
extern const char *g_00878974;

namespace tState_Namespace_SupplyDock
{

// The class is in unsorted/tState_SupplyDock.h; empty lines keep the line numbers.



































// FUNCTION: STARFLEETOP 0x00484ca1
tState_SupplyDock::tState_SupplyDock()
{
	m_0c = false;
}

// FUNCTION: STARFLEETOP 0x00484cfa
// FUNCTION: STARFLEETOP 0x00484d16
tState_SupplyDock::~tState_SupplyDock()
{
	((fn_005d80e0_NoArg)fn_005d80e0)();
}

// FUNCTION: STARFLEETOP 0x00484da0
bool tState_SupplyDock::vfunction2()
{
	fn_0048565e();
	((fn_004d2797_owner *)&m_14)->fn_004d2797(0x11000, g_0084bb04, 0);
	((fn_004d2797_owner *)&m_14)->fn_004d2797(0x11001, g_0084bafc, 0);
	((fn_004d2797_owner *)&m_14)->fn_004d2797(0x11002, g_0084baf4, 0);
	((fn_004d27fa_owner *)&m_14)->fn_004d27fa(g_0084badc);
	fn_004d31ed("MPSpacedock", 1, g_0084b5d8, 800, 600);
	m_78 = 0;
	fn_004d3564("MPSpacedock", "MetaSpacedockRadio", 0);
	m_b4 = -1;
	m_b8 = true;
	fn_0048573d();
	fn_004d33a8(0x11003, 0);
	return true;
}

// FUNCTION: STARFLEETOP 0x00484e47
bool tState_SupplyDock::vfunction4()
{
	fn_0048575c();
	if (m_10)
	{
		delete m_10;
		m_10 = 0;
	}
	tGameState::vfunction3();
	fn_004d32c4("MPSpacedock");
	return true;
}

// FUNCTION: STARFLEETOP 0x00484e77
void tState_SupplyDock::vfunction3()
{
	c_0046aa10_message msg;
	tStoresState stores;
	int total = 0;
	std::stringstream stream;

	for (int i = 0; i < m_7c; i++)
	{
		total += gObject_0092deb4->vfunction36(gObject_0092deb4->vfunction19(i));
		total += gObject_0092deb4->vfunction23(i);
		total += m_10[i]->dc_GetTotalCostAndStores(&stores);
	}
	stream << total;
	((fn_004d27fa_owner *)&m_14)->fn_004d288f(g_0084badc)->fn_004d2573(stream.str());

	if (m_b8)
	{
		m_b8 = false;
		fn_00485285();
	}

	while (fn_0046aa10(&msg))
	{
		if (msg.id > 8)
		{
			switch (msg.id)
			{
			case 0x10000:
			case 0x10004:
				fn_0046a713();
				return;
			case 0x10002:
				break;
			case 0x11000:
				if (m_7c != 0 && m_10[m_b4] != 0)
					m_78 = m_10[m_b4]->fn_00487de4(fn_004d3551((long)"MPSpacedock", (long)g_00878974) - 1);
				break;
			case 0x11001:
				if (m_7c != 0 && m_10[m_b4] != 0)
					m_10[m_b4]->dc_ResetShownItemPanel();
				break;
			case 0x1100a:
			case 0x1100b:
			case 0x1100c:
				fn_004855da(msg.id - 0x1100a);
				break;
			case 0x11004:
			case 0x11005:
			case 0x11006:
				fn_004855da(msg.id - 0x11004);
				break;
			default:
				if (m_7c != 0 && m_10[m_b4] != 0)
					((fn_00487f9d_owner *)m_10[m_b4])->fn_00487f9d((int)&msg);
				break;
			case 0x11002:
				fn_00485137();
				fn_0046a713();
				break;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004850c6
void tState_SupplyDock::vfunction15(c_0046aa10_message *param_1)
{
	switch (param_1->m_04)
	{
	case 0x106:
		if (g_p008cc580->vfunction5("Debug", "DebugKeys", 0))
			param_1->id = 0x10003;
		break;
	case 0x105:
		if (g_p008cc580->vfunction5("Debug", "DebugKeys", 0))
			param_1->id = 0x10002;
		break;
	case 0x103:
		param_1->id = 0x10004;
		break;
	case 0x102:
		param_1->id = 0x10000;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x00485137
void tState_SupplyDock::fn_00485137()
{
	tStoresState stores;
	tDamageState damage;
	tStoresState shipStores;
	tOfficerList officers;

	if (m_7c != 0)
	{
		for (int i = 0; i < m_7c; i++)
		{
			g_00915724[i] = m_10[i]->dc_GetTotalCostAndStores(&stores);
			((c_004280f1 *)&stores.m0c)->fn_0045193a(stores.m0c.m14);
			tShipSystemMask *mask = gObject_0092deb4->vfunction85(i);
			if (mask)
			{
				// HYPOTHESIS: 0x00447c21 and 0x00447bbb are members of tShipSystemMask;
				// fn_00447000.cpp writes them on a view.
				((c_00447bbb *)mask)->fn_00447c21((c_00450e41 *)&damage, (c_004457b7 *)&shipStores, (c_004526cb *)&officers);
				shipStores.fn_004457b7(stores);
				((c_00447bbb *)mask)->fn_00447bbb((c_00447bbb_arg *)&damage, (c_00447bbb_arg *)&shipStores, (c_00447bbb_arg *)&officers);
				gObject_0092deb4->vfunction84(mask, i);
			}
		}
		((fn_0048575c_WithThis)fn_0048575c)(this);
	}
}

// Builds the pages of the player's ships again, at most three, and shows the page shown before.
// HYPOTHESIS: 0x004023bb returns a vector of ship type names for a race and a year.
// MATCH-ONLY: the casts name the folded accessors and the fighters' push_back as claimed.
// FUNCTION: STARFLEETOP 0x00485285
void tState_SupplyDock::fn_00485285()
{
	((fn_0048575c_WithThis)fn_0048575c)(this);
	gObject_0092deb4->vfunction9();

	for (m_7c = 0; m_7c < tSupplyDockShipInfo::kMaxDisplayableOwnedShips; m_7c++)
	{
		tShipSystemMask *mask = gObject_0092deb4->vfunction85(m_7c);
		tDamageState damage;
		tStoresState stores;
		tOfficerList officers;
		tStoresState::tItemRates rates;

		int race = mask->field_0x88;
		std::vector<std::string> *names = (std::vector<std::string> *)g_008930f8.fn_004023bb(race, fn_005c7fb3((char *)&gObject_0090b730));
		if (names->size() != 0)
		{
			for (std::vector<std::string>::iterator it = names->begin(); it != names->end(); it++)
			{
				tShipSpecs specs;
				bool found = g_008949a0.dc_FindShipSpecs(it->c_str(), &specs);
				if (found)
					((fn_00452a47_owner *)&rates.m48)->fn_00452a47((int)&tStoresState::tFighterInfo(std::string(specs.m_14), specs.m_5dc));
			}
		}

		if (mask && (unsigned long)m_7c < (unsigned long)gObject_0092deb4->vfunction9())
		{
			damage.fn_00450e41(*(tDamageState *)mask->fn_00447cf2());
			stores.fn_004457b7(*(tStoresState *)mask->fn_00447ce4());
			officers = *(tOfficerList *)mask->fn_00447ceb();
			((tStoresState::tMissileInfo *)((c_00427db2 *)&stores)->fn_0055e60f())->fn_00451818();

			m_10[m_7c] = new tSupplyDockShipInfo((long)"MPSpacedock", (long)fn_00607dce(), (long)g_00878974, m_7c,
				(long)&damage, (long)&stores, (long)&officers,
				gObject_0092deb4->vfunction21(m_7c)->mCharStr(0), gObject_0092deb4->vfunction19(m_7c), 0, rates,
				gObject_0092deb4->vfunction39(), 0);
		}
		else
			break;
	}

	if (m_7c > 0)
	{
		if (m_b4 > -1 && m_b4 < m_7c)
			fn_004855da(m_b4);
		else
			fn_004855da(0);
	}
}

// FUNCTION: STARFLEETOP 0x004855da
void tState_SupplyDock::fn_004855da(long ship)
{
	if (ship < m_7c && m_10[ship] != 0)
	{
		long panel = m_78;
		if (ship == m_b4)
		{
			if (m_10[m_b4] != 0)
				m_10[m_b4]->dc_SetSelected(1);
		}
		else if (m_b4 != -1 && m_10[m_b4] != 0)
		{
			panel = m_10[m_b4]->dc_GetShownItemPanel();
			m_10[m_b4]->dc_SetSelected(0);
		}
		m_b4 = ship;
		m_78 = m_10[ship]->dc_SelectShip(panel);
	}
}

// FUNCTION: STARFLEETOP 0x00485658
char *tState_SupplyDock::vfunction13()
{
	return "SupplyDock";
}

}
