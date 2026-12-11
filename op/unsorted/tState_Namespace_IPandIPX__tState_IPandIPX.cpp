// Unit:      unsorted/tState_Namespace_IPandIPX__tState_IPandIPX.cpp
// Functions: 0x00473c84 to 0x00474fab, 19 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"

namespace tState_Namespace_IPandIPX
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_IPandIPX : public tGameState
{
public:
	void fn_00474db0( char *name, long index );
	tState_IPandIPX();
	virtual ~tState_IPandIPX();
	virtual void vfunction6( int param_1 );	// slot 5
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15( c_0046aa10_message *param_1 );	// slot 14

	// HYPOTHESIS: members not named here are not recovered; the object at 0xd0 is of the class
	// whose method 0x0046b995 tState_Skirmish also calls from this slot.
	char				fUnknown_000c[0x50 - 0x0c];
	// HYPOTHESIS: the string at +0x68 and the notification at +0x50 identify a value.
	tValueI<tString>	field_0x50;
	char				fUnknown_0090[0xd0 - 0x90];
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

// FUNCTION: STARFLEETOP 0x004741fd
void tState_IPandIPX::vfunction15( c_0046aa10_message *param_1 )
{
	switch (param_1->m_04)
	{
	case 0x103:
		param_1->id = 0x102;
		break;
	case 0x102:
		fn_004d3774(0x1000d);
		break;
	}
}

// HYPOTHESIS: a state member by the calls from 0x00473c8a and 0x00473e87.
// FUNCTION: STARFLEETOP 0x00474db0
void tState_IPandIPX::fn_00474db0( char *name, long index )
{
	tStringGroupTag *tag = new tStringGroupTag( name );
	field_0x50 = tag->mGetString( index );
	if (tag)
		delete tag;
}

}

// FUNCTION: STARFLEETOP 0x00474e59
tState_Namespace_IPandIPX::tState_IPandIPX g_009106a8;
