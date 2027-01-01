//	tShipCommand.cpp: tShipCommand, an order given to a ship.
// Evidence:  class (RTTI; original file unknown)

#include "tShipCommand.h"

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096eab0; its name is not known.
// FUNCTION: STARFLEETOP 0x0052414b
// FUNCTION: STARFLEETOP 0x0052415c
g_0096d858_Owner g_0096eab0;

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
