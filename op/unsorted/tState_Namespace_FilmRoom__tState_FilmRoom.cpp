//	tState_Namespace_FilmRoom__tState_FilmRoom.cpp: tState_Namespace_FilmRoom::tState_FilmRoom.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the state's name, a pointer variable at 0x0084498c to "FilmRoom".
extern char *g_0084498c;

// HYPOTHESIS: a table of 15 pairs of words at 0x008449ac, the first of each pair a control name
// ("GoBack" first); this function does not read the second.
extern char *g_008449ac[15][2];

// HYPOTHESIS: a pointer variable at 0x0090d5fc to a control name.
extern char *g_0090d5fc;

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

// FUNCTION: STARFLEETOP 0x004636e2
void tState_FilmRoom::fn_004636e2()
{
	for (int i = 0; i < 15; i++)
		fn_004d35fa(g_008449ac[i][0]);
	delete fn_004d35bf(g_0090d5fc, false);
	fn_004d35bf("FileName", false);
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
