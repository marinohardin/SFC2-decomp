//	tCommandCombatStyleCapture.cpp: tCommandCombatStyleCapture, a command derived from tShipAction.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tCommandCombatStyleCapture.h"

// FUNCTION: STARFLEETOP 0x0052447f
tCommandCombatStyleCapture::tCommandCombatStyleCapture(int param_1)
	: tShipAction(0x17, param_1)
{
}

// FUNCTION: STARFLEETOP 0x00524499
int tCommandCombatStyleCapture::vfunction1()
{
	return (int)new tCommandCombatStyleCapture(*this);
}
