// Unit:      unsorted/tBatterySystem.cpp
// Functions: 0x004368c8 to 0x004368e4, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the base and the two value objects are as tBaseWeapon's, whose destructor this one
// matches member for member; only what it needs is declared.
class tBatterySystem : public tRepairableShipSystem
{
public:
	virtual ~tBatterySystem();

	tValue<long>	field_80;
	tMinMaxFloat	field_9c;
};

// FUNCTION: STARFLEETOP 0x004368e4
tBatterySystem::~tBatterySystem()
{
}
