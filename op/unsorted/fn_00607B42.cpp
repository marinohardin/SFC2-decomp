#include <string>

#include "unsorted/tValueBase.h"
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

// FUNCTION: STARFLEETOP 0x00607dce
fn_0060810e_entry *fn_00607dce()
{
    return g_00c3a68c;
}

class tListData;

// RTTI: tValue<tListData> (vtable 0x007b6320). Only its out-of-line constructor (0x0060a82b)
// is declared; its value and slots are not needed here.
template <>
class tValue<tListData> : public tValueBase
{
public:
    tValue();
};

// RTTI: tDropListData (vtable 0x007a17c4).
// HYPOTHESIS: it derives directly from tValue<tListData>, whose constructor it calls.
class tDropListData : public tValue<tListData>
{
public:
    tDropListData();
};

// FUNCTION: STARFLEETOP 0x00607f98
tDropListData::tDropListData() : tValue<tListData>()
{
}
