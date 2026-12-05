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
