//	tShipCommand.cpp: tShipCommand, an order given to a ship.
// Evidence:  class (RTTI; original file unknown)

#include "tShipCommand.h"

// FUNCTION: STARFLEETOP 0x0052416e
tShipCommand::tShipCommand(int param_1, int param_2)
	: field_4(param_1), field_8(param_2), field_c(0), field_d(0)
{
}

// FUNCTION: STARFLEETOP 0x0052418f
// FUNCTION: STARFLEETOP 0x005241ab
tShipCommand::~tShipCommand()
{
}
