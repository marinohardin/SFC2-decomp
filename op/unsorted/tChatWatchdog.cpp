// Unit:      unsorted/tChatWatchdog.cpp
// Functions: 0x005cb3c5 to 0x005cb4b6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

// The class adds no member to its base (unsorted/tServerWatchdog.h).
class tChatWatchdog : public tServerWatchdog
{
public:
	virtual ~tChatWatchdog();
};

// FUNCTION: STARFLEETOP 0x005cb48f
// FUNCTION: STARFLEETOP 0x005cb4ab
tChatWatchdog::~tChatWatchdog()
{
}
