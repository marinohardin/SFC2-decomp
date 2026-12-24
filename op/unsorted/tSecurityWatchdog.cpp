// Unit:      unsorted/tSecurityWatchdog.cpp
// Functions: 0x005d07ec to 0x005d08dd, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

// HYPOTHESIS: derived from tServerWatchdog like the other watchdogs; adds no member.
class tSecurityWatchdog : public tServerWatchdog
{
public:
	virtual ~tSecurityWatchdog();
};

// FUNCTION: STARFLEETOP 0x005d08b6
// FUNCTION: STARFLEETOP 0x005d08d2
tSecurityWatchdog::~tSecurityWatchdog()
{
}
