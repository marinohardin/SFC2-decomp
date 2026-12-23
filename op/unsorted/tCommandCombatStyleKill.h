//	tCommandCombatStyleKill.h: tCommandCombatStyleKill, a command derived from tShipAction.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandCombatStyleKill_h
#define tCommandCombatStyleKill_h 1

#include "unsorted/tShipCommand.h"

class tCommandCombatStyleKill : public tShipAction
{
public:
	tCommandCombatStyleKill(int param_1);
	virtual int vfunction1();               // 0x005244e6
};

#endif	// tCommandCombatStyleKill_h
