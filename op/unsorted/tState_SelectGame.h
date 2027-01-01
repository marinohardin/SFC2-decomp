#ifndef tState_SelectGame_h
#define tState_SelectGame_h

#include "unsorted/tGameState.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: derived from tGameState like the other states. Only the slots needed here are declared.
namespace tState_Namespace_Setup
{

class tState_SelectGame : public tGameState
{
public:
	tState_SelectGame();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();

	// HYPOTHESIS: field_0d is set while the exit dialog is up; the meaning of field_0c is not known.
	bool field_0c;
	bool field_0d;
	// This state's name, as vfunction13 returns it.
	const char *field_10;
	// HYPOTHESIS: the member follows the destructor at 0x0047b8bc.
	fn_005717f7_vector field_14;
};

}

#endif
