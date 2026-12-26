//	tCommandTacticSnipe.cpp: tCommandTacticSnipe, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

// The class is in unsorted/tCommandTacticSnipe.h; empty lines keep the line numbers.
#include "unsorted/tCommandTacticSnipe.h"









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
