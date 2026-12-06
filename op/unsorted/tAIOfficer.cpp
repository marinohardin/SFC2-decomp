//	tAIOfficer.cpp: tAIOfficer, the base of a ship captain's AI officers.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tAIOfficer.h"

// FUNCTION: STARFLEETOP 0x0051a065
tAIOfficer::tAIOfficer(int aParam)
	: fShipID(aParam), fField08(true), fField0c(1.0f), fField10(0)
{
}

// FUNCTION: STARFLEETOP 0x0051a084
// FUNCTION: STARFLEETOP 0x0051a0a0
tAIOfficer::~tAIOfficer()
{
}

// FUNCTION: STARFLEETOP 0x0051a0a7
void tAIOfficer::vfunction4(int param_1)
{
	fField08 = *(bool *)&param_1;	// MATCH-ONLY: the original stores the argument's low byte
}
