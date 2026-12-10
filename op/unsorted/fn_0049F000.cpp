// Unit:      unsorted/fn_0049F000.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

#include "unsorted/tActualPlayer.h"

extern tActualPlayer *g_00917cdc;

// FUNCTION: STARFLEETOP 0x0049f46c
tActualPlayer *fn_0049f46c()
{
	if (!g_00917cdc)
		g_00917cdc = new tActualPlayer;
	return g_00917cdc;
}
