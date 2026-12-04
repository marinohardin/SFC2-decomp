//	tState_Namespace_CustomizeMultiplayer__tState_CustomizeMultiplayer.cpp: tState_Namespace_CustomizeMultiplayer::tState_CustomizeMultiplayer.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"

namespace tState_Namespace_CustomizeMultiplayer
{

class tState_CustomizeMultiplayer : public tGameState
{
public:
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();

	// HYPOTHESIS: members before 0x11c are not recovered; the object at 0x11c is of the class
	// whose method 0x0046b995 tState_Skirmish also calls from this slot.
	char				fUnknown_000c[0x110];
	fn_0046b650_Object	field_0x11c;
};

// FUNCTION: STARFLEETOP 0x00461c61
char *tState_CustomizeMultiplayer::vfunction13()
{
	return "CustomizeMultiplayer";
}

// FUNCTION: STARFLEETOP 0x00462064
void tState_CustomizeMultiplayer::vfunction6( int param_1 )
{
	field_0x11c.fn_0046b995();
}

}	// namespace tState_Namespace_CustomizeMultiplayer
