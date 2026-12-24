// Unit:      unsorted/tStrength.cpp
// Functions: 0x005355b0 to 0x00535782, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tStrength.h"
#include "unsorted/fn_00463046_owner.h"

// FUNCTION: STARFLEETOP 0x00535635
tStrength::tStrength(std::vector<tShipStrength> ships)
{
	for (std::vector<tShipStrength>::iterator it = ships.begin(); it != ships.end(); ++it)
	{
		// MATCH-ONLY: push_back is reached through the folded copy claimed at 0x00463046.
		((fn_00463046_owner*)&field_0x14)->fn_00463046((int)&*it);
	}

	if (ships.size() == 0)
	{
		field_0x10 = 0;
		field_0xc = 0;
	}
	else
	{
		field_0xc = 1;
		if (ships.size() > 3)
		{
			ships.resize(3);
			field_0x10 = 3;
		}
		else
		{
			field_0x10 = ships.size();
		}
	}
}
