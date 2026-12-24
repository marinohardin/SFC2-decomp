#include <string>

#include "unsorted/tValueBase.h"
#include "unsorted/c_auto_ptr.h"
#include "unsorted/tPanelMgr.h"

class fn_0060a54d_class;

// FUNCTION: STARFLEETOP 0x00607b75
// FUNCTION: STARFLEETOP 0x00607b42
std::string g_00c3a5c0 = "MessengerRelayNameC";
// FUNCTION: STARFLEETOP 0x00607bcb
// FUNCTION: STARFLEETOP 0x00607b98
std::string g_00c3a5b0 = "cRaceIcons";

// HYPOTHESIS: the type of the global at 0x00c3a5a0 is unnamed; its initializer only zeroes a
// byte and the dword after it, which std::pair's default constructor does for these types.
// FUNCTION: STARFLEETOP 0x00607d2b
std::pair<bool, long> g_00c3a5a0;

// HYPOTHESIS: the table fn_0060810e builds; its entry type is declared in unsorted/tPanelMgr.cpp.
struct fn_0060810e_entry;

extern fn_0060810e_entry *g_00c3a68c;

// MATCH-ONLY: the exe calls the assignment at 0x0060a84f and the destructor at 0x00607364 for this
// global; other types' instances are folded there.
// FUNCTION: STARFLEETOP 0x00607d61
fn_0060a54d_class *fn_00607d61()
{
	c_auto_ptr<tPanelMgr> &owner = reinterpret_cast<c_auto_ptr<tPanelMgr> &>( g_00c3a5a0 );
	if ( owner.get() == 0 )
		owner = c_auto_ptr<tPanelMgr>( new tPanelMgr );
	return reinterpret_cast<fn_0060a54d_class *>( owner.get() );
}

// FUNCTION: STARFLEETOP 0x00607dce
fn_0060810e_entry *fn_00607dce()
{
    return g_00c3a68c;
}

// The class is in unsorted/tDropListData.h; empty lines keep the line numbers.
#include "unsorted/tDropListData.h"

















// FUNCTION: STARFLEETOP 0x00607f98
tDropListData::tDropListData() : tValue<tListData>()
{
}
