// unsorted/tSystemButton_004D6978.cpp

#include "unsorted/tRepairBtn.h"

// HYPOTHESIS: a factory for tRepairBtn; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004d6978
tRepairBtn *fn_004d6978()
{
	return new tRepairBtn;
}

// FUNCTION: STARFLEETOP 0x004d69cd
void tSystemButton::vfunction51( tIndividualShipSystem *system )
{
	field_180 = system;
}

// FUNCTION: STARFLEETOP 0x004d69da
tIndividualShipSystem *tSystemButton::vfunction52()
{
	return field_180;
}
