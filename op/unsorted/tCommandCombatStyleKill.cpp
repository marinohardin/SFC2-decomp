//	tCommandCombatStyleKill.cpp: tCommandCombatStyleKill, a command derived from tShipAction.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"

class tCommandCombatStyleKill : public tShipAction
{
public:
	tCommandCombatStyleKill(int param_1);
	virtual int vfunction1();               // 0x005244e6
};

// FUNCTION: STARFLEETOP 0x005244cc
tCommandCombatStyleKill::tCommandCombatStyleKill(int param_1)
	: tShipAction(0x16, param_1)
{
}

// FUNCTION: STARFLEETOP 0x005244e6
int tCommandCombatStyleKill::vfunction1()
{
	return (int)new tCommandCombatStyleKill(*this);
}
