// Unit:      unsorted/fn_00600A82.cpp
// Functions: 0x00600a82 to 0x00600ab8, 3 in op/UNITS.tsv
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00600be5_holder.h"
#include "unsorted/tMessageDialog.h"

// HYPOTHESIS: the global's class and name are not known; its destructor is the funclet at 0x00600a9d.
struct fn_00600a82_object
{
	fn_00600a82_object()
	{
		m_flag = 0;
		m_value = 0;
	}
	// MATCH-ONLY: the destructor is the holder's (0x00600c26), which the atexit destructor jumps to.
	~fn_00600a82_object() { reinterpret_cast<fn_00600be5_holder*>(this)->~fn_00600be5_holder(); }
	char m_flag;
	int m_value;
};

// HYPOTHESIS: a static data member (its atexit destructor tests a guard byte); the class that
// owns it is not known.
class g_00c39e60_Owner
{
public:
	static fn_00600a82_object g_00c39e60;
};

// FUNCTION: STARFLEETOP 0x00600a9d
// FUNCTION: STARFLEETOP 0x00600a91
// FUNCTION: STARFLEETOP 0x00600a82
fn_00600a82_object g_00c39e60_Owner::g_00c39e60;

// HYPOTHESIS: the global is an owning-pointer holder of the one tMessageDialogGlobal.
// FUNCTION: STARFLEETOP 0x00600ab8
tMessageDialogGlobal* fn_00600ab8()
{
	if (g_00c39e60_Owner::g_00c39e60.m_value == 0)
	{
		reinterpret_cast<fn_00600be5_holder&>(g_00c39e60_Owner::g_00c39e60).fn_00600be5(fn_00600be5_holder(
			reinterpret_cast<fn_00600be5_target*>(new tMessageDialogGlobal)));
	}
	return reinterpret_cast<tMessageDialogGlobal*>(g_00c39e60_Owner::g_00c39e60.m_value);
}
