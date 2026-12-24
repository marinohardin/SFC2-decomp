// Unit:      unsorted/fn_005CE1C5.cpp
// Functions: 0x005ce1c5 to 0x005ce1c5, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"
#include "unsorted/tNotifyCtrlS.h"
#include "unsorted/fn_005cf073_owner.h"

// HYPOTHESIS: the member at +0xd4; only the call of 0x005cf073 on it is evidence.
// MATCH-ONLY: an inline constructor, so the call is made while the members are built.
class fn_005ce1c5_other : public fn_005cf073_owner
{
public:
	fn_005ce1c5_other() { fn_005cf073(); }
	char m_00[4];
};

// HYPOTHESIS: a relay (it builds tRelay and sets its own vftable last); the owner's name is not recovered.
class fn_005ce1c5_owner : public tRelay
{
public:
	fn_005ce1c5_owner();
	virtual ~fn_005ce1c5_owner();

	tNotifyCtrlS *m_d0;
	fn_005ce1c5_other m_d4;
};

// FUNCTION: STARFLEETOP 0x005ce1c5
fn_005ce1c5_owner::fn_005ce1c5_owner() : m_d0( new tNotifyCtrlS )
{
}
