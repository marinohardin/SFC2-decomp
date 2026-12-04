//	tState_Namespace_GameBrowser__tState_GameBrowser.cpp: tState_Namespace_GameBrowser::tState_GameBrowser.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"

namespace tState_Namespace_GameBrowser
{

class tState_GameBrowser : public tGameState
{
public:
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();

	// HYPOTHESIS: members not named here are not recovered; the object is of the class whose
	// method 0x0046b995 tState_Skirmish also calls from this slot.
	char				fUnknown_000c[0xcc];
	fn_0046b650_Object	field_0x0d8;
};

// FUNCTION: STARFLEETOP 0x00464d49
char *tState_GameBrowser::vfunction13()
{
	return "GameBrowser";
}

// FUNCTION: STARFLEETOP 0x004658e3
void tState_GameBrowser::vfunction6( int param_1 )
{
	field_0x0d8.fn_0046b995();
}

}	// namespace tState_Namespace_GameBrowser
