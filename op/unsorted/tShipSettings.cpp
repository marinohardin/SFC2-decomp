// Unit:      unsorted/tShipSettings.cpp
// HYPOTHESIS: original file unknown; the class name comes from RTTI.
#include "Common/Thread/Optex.h"

// Only the members the destructor shows are declared.
class tShipSettings
{
public:
	virtual ~tShipSettings();

	// HYPOTHESIS: a lock at +0x4, destroyed by the destructor; the member's name is not recovered.
	tOptex m04;
};

// FUNCTION: STARFLEETOP 0x0058f928
// FUNCTION: STARFLEETOP 0x0058f944
tShipSettings::~tShipSettings()
{
}
