// Unit:      unsorted/tMessengerWatchdog.cpp
// Functions: 0x005cf232 to 0x005cf323, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

// HYPOTHESIS: derived from tServerWatchdog like the other watchdogs; adds no member.
class tMessengerWatchdog : public tServerWatchdog
{
public:
	virtual ~tMessengerWatchdog();
};

// FUNCTION: STARFLEETOP 0x005cf2fc
// FUNCTION: STARFLEETOP 0x005cf318
tMessengerWatchdog::~tMessengerWatchdog()
{
}
