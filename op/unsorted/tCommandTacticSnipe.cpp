//	tCommandTacticSnipe.cpp: tCommandTacticSnipe, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "tShipCommand.h"

class tCommandTacticSnipe : public tShipCommand
{
public:
	tCommandTacticSnipe(int param_1, int param_2);
	virtual int vfunction1();               // 0x0052426f

	int field_10;                           // +0x10, the first constructor argument
};

// FUNCTION: STARFLEETOP 0x0052424e
tCommandTacticSnipe::tCommandTacticSnipe(int param_1, int param_2)
	: tShipCommand(0x1f, param_2)
{
	field_10 = param_1;
}

// FUNCTION: STARFLEETOP 0x0052426f
int tCommandTacticSnipe::vfunction1()
{
	return (int)new tCommandTacticSnipe(*this);
}
