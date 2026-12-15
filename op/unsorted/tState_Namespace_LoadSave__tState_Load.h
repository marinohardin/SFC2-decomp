//	tState_Namespace_LoadSave__tState_Load.h: the game state that loads a saved game.
// Evidence:  class (RTTI .?AVtState_Load@tState_Namespace_LoadSave@@, parent tGameState,
//            vtable 0x0079ed18; original file unknown)

#ifndef tState_Namespace_LoadSave__tState_Load_h
#define tState_Namespace_LoadSave__tState_Load_h 1

#include "unsorted/tGameState.h"

// Size 12 (RTTI class recovery): tGameState's, no member of its own. The constructor
// (0x0046b600) calls tGameState's and stores the vtable. Slot 0 is a deleting destructor the
// linker shares with tState_EndSkirmish (0x00495f9a), so no destructor is declared. The
// overrides, by vtable slot: 1 (0x0046b47d), 2 (0x0046b48b: waits for message 0x102, else
// switches to "Tactical"), 5 (0x0046b4d5), 12 (0x0046b477, the state's name) and 14
// (0x00484799, which sets the message's id from its second word).
namespace tState_Namespace_LoadSave { class tState_Load : public tGameState
{
public:
	tState_Load();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual void vfunction6(int param_1);
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *param_1);
};

}

typedef char tState_Load_size_is_0xc[sizeof(tState_Namespace_LoadSave::tState_Load) == 0xc ? 1 : -1];

#endif	// tState_Namespace_LoadSave__tState_Load_h
