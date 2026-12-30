// Unit:      unsorted/tState_Namespace_SupplyDock__tState_SupplyDock.cpp
// Functions: 0x00484ca1 to 0x00485658, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <sstream>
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
















// HYPOTHESIS: control names in writable data: "SpacedockRadio", "Reset", one whose text is not
// recovered, and "Spacedock_Total_Cost".
extern char g_0084bb04[];
extern char g_0084bafc[];
extern char g_0084baf4[];
extern char g_0084badc[];
// HYPOTHESIS: a table handed to fn_004d31ed; its type is not known.
extern char g_0084b5d8[];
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
