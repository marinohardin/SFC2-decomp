// Unit:      unsorted/tEconomySettings.cpp
// Functions: 0x005a8291 to 0x005a8331, 3 in op/UNITS.tsv

#include "unsorted/tEconomySettings.h"












// FUNCTION: STARFLEETOP 0x005a8315
// FUNCTION: STARFLEETOP 0x005a8331
tEconomySettings::~tEconomySettings()
{
	// Waits for a thread still holding the lock before it is destroyed.
	m04.Enter();
	m04.Leave();
}
