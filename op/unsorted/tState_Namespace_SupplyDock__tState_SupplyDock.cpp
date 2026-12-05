// Unit:      unsorted/tState_Namespace_SupplyDock__tState_SupplyDock.cpp
// Functions: 0x00484ca1 to 0x00485658, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: a free function; nothing recovered here shows that it takes the state.
void fn_0048575c();

namespace tState_Namespace_SupplyDock
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot and members
// recovered here are declared.
class tState_SupplyDock : public tGameState
{
public:
	virtual ~tState_SupplyDock();
	virtual bool vfunction4();
	virtual char *vfunction13();

	char pad_0c[0x10 - 0x0c];
	// HYPOTHESIS: a heap block the state owns; its element type is not recovered.
	char *m_10;
};

// FUNCTION: STARFLEETOP 0x00484cfa
// FUNCTION: STARFLEETOP 0x00484d16
tState_SupplyDock::~tState_SupplyDock()
{
	// The members at +0x14 (destroyed by 0x004d2636), +0x80 and +0x98 (each runs 0x00485924 or
	// 0x004858f3, then destroys a tOptex at its +4) are not declared yet, so this stays partial.
	vfunction3();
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

// FUNCTION: STARFLEETOP 0x00485658
char *tState_SupplyDock::vfunction13()
{
	return "SupplyDock";
}

}
