// Unit:      unsorted/tState_Namespace_Upsell__tState_Upsell.cpp
// Functions: 0x00489395 to 0x004895bd, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"

namespace tState_Namespace_Upsell
{

// HYPOTHESIS: derives from tGameState, as the other states do, with a string at +0x1c after
// 0x10 unrecovered bytes; only the override of the pure virtual is declared beside them. The
// destructor is implicit.
class tState_Upsell : public tGameState
{
public:
	tState_Upsell();
	virtual char *vfunction13();

	char field_0c[0x10];
	tString field_1c;
};

}
// FUNCTION: STARFLEETOP 0x00489572
// FUNCTION: STARFLEETOP 0x00489568
tState_Namespace_Upsell::tState_Upsell g_00915c48;

// The constructor's definition below makes this unit emit the implicit destructor with the
// vftable.
// FUNCTION: STARFLEETOP 0x00489588 ??1tState_Upsell@tState_Namespace_Upsell@@UAE@XZ

namespace tState_Namespace_Upsell
{

// FUNCTION: STARFLEETOP 0x004895bd
tState_Upsell::tState_Upsell()
{
}

}
