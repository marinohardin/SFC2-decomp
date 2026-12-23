//	tCommandTacticOverrun.cpp: tCommandTacticOverrun, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tCommandTacticOverrun.h"

// FUNCTION: STARFLEETOP 0x005241ee
tCommandTacticOverrun::tCommandTacticOverrun(int param_1, int param_2)
	: tShipCommand(0x1e, param_2)
{
	field_10 = param_1;
}

// FUNCTION: STARFLEETOP 0x0052420f
int tCommandTacticOverrun::vfunction1()
{
	return (int)new tCommandTacticOverrun(*this);
}
