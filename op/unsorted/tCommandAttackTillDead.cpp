//	tCommandAttackTillDead.cpp: tCommandAttackTillDead, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "tShipCommand.h"

class tCommandAttackTillDead : public tShipCommand
{
public:
	tCommandAttackTillDead(int param_1, int param_2);
	virtual int vfunction1();               // 0x005242cf

	int field_10;                           // +0x10, the first constructor argument
};

// FUNCTION: STARFLEETOP 0x005242ae
tCommandAttackTillDead::tCommandAttackTillDead(int param_1, int param_2)
	: tShipCommand(0x23, param_2)
{
	field_10 = param_1;
}

// FUNCTION: STARFLEETOP 0x005242cf
int tCommandAttackTillDead::vfunction1()
{
	return (int)new tCommandAttackTillDead(*this);
}
