// Unit:      unsorted/tServerSettings.cpp
// Functions: 0x005d4889 to 0x005d48d7, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Settings.h"

// HYPOTHESIS: derived from tSettings; adds no member the destructor destroys.
class tServerSettings : public tSettings
{
public:
	virtual ~tServerSettings();
};

// FUNCTION: STARFLEETOP 0x005d48bb
// FUNCTION: STARFLEETOP 0x005d48d7
tServerSettings::~tServerSettings()
{
}
