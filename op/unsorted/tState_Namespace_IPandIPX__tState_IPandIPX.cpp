// Unit:      unsorted/tState_Namespace_IPandIPX__tState_IPandIPX.cpp
// Functions: 0x00473c84 to 0x00474fab, 19 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"

namespace tState_Namespace_IPandIPX
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_IPandIPX : public tGameState
{
public:
	virtual void vfunction6( int param_1 );	// slot 5
	virtual char *vfunction13();	// slot 12

	// HYPOTHESIS: members not named here are not recovered; the object at 0xd0 is of the class
	// whose method 0x0046b995 tState_Skirmish also calls from this slot.
	char				fUnknown_000c[0xd0 - 0x0c];
	fn_0046b650_Object	field_0x0d0;
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00473c84
char *tState_IPandIPX::vfunction13()
{
	return "IPandIPX";
}

// FUNCTION: STARFLEETOP 0x004741ef
void tState_IPandIPX::vfunction6( int param_1 )
{
	field_0x0d0.fn_0046b995();
}

}
