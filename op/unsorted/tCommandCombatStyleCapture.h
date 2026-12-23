//	tCommandCombatStyleCapture.h: tCommandCombatStyleCapture, a command derived from tShipAction.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandCombatStyleCapture_h
#define tCommandCombatStyleCapture_h 1

#include "unsorted/tShipCommand.h"

class tCommandCombatStyleCapture : public tShipAction
{
public:
	tCommandCombatStyleCapture(int param_1);
	virtual int vfunction1();               // 0x00524499
};

#endif	// tCommandCombatStyleCapture_h
