//	tState_Namespace_FilmRoom__tState_FilmRoom.cpp: tState_Namespace_FilmRoom::tState_FilmRoom.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"

// HYPOTHESIS: the state's name, a pointer variable at 0x0084498c to "FilmRoom".
extern char *g_0084498c;

namespace tState_Namespace_FilmRoom
{

class tState_FilmRoom : public tGameState
{
public:
	virtual char *vfunction13();
};

// FUNCTION: STARFLEETOP 0x00463612
char *tState_FilmRoom::vfunction13()
{
	return g_0084498c;
}

}
