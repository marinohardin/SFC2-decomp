//	tState_Namespace_FilmRoom__tState_FilmRoom.cpp: tState_Namespace_FilmRoom::tState_FilmRoom.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the state's name, a pointer variable at 0x0084498c to "FilmRoom".
extern char *g_0084498c;

namespace tState_Namespace_FilmRoom
{

class tState_FilmRoom : public tGameState
{
public:
	virtual char *vfunction13();
	virtual bool vfunction4();
	// HYPOTHESIS: a member, as the call passes this in ecx.
	void fn_004636e2();

	// HYPOTHESIS: the types and meanings of the members at 0x0c and 0x50.
	int m_0c;
	char pad_10[0x50 - 0x10];
	char *m_50;
};

// FUNCTION: STARFLEETOP 0x00463612
char *tState_FilmRoom::vfunction13()
{
	return g_0084498c;
}

// FUNCTION: STARFLEETOP 0x0046395c
bool tState_FilmRoom::vfunction4()
{
	fn_004636e2();
	fn_004d32c4(m_50);
	m_0c = 0;
	return true;
}

}
