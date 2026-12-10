// Unit:      unsorted/tEconomySettings.cpp
// Functions: 0x005a8291 to 0x005a8331, 3 in op/UNITS.tsv

#include "Common/Thread/Optex.h"

// HYPOTHESIS: only the members the destructor shows are declared; the name of the member is
// not recovered, and the settings that follow it (from +0x18) are not declared yet.
class tEconomySettings
{
public:
	virtual ~tEconomySettings();

protected:
	tOptex	m04;
};

// FUNCTION: STARFLEETOP 0x005a8315
// FUNCTION: STARFLEETOP 0x005a8331
tEconomySettings::~tEconomySettings()
{
	// Waits for a thread still holding the lock before it is destroyed.
	m04.Enter();
	m04.Leave();
}
