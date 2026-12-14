// Unit:      unsorted/tAITractorOfficer.cpp
// Functions: 0x0051b6a2 to 0x0051bc19, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"

// FUNCTION: STARFLEETOP 0x0051b5ba
bool tAITractorOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	return false;
}

// FUNCTION: STARFLEETOP 0x0051b70e
void tAITractorOfficer::vfunction6()
{
	// MATCH-ONLY: a flag of this class at +0x30, not declared yet: giving the class its members
	// changes the size tAICaptain's constructor allocates, and so that function's recorded score.
	// HYPOTHESIS: the flag is a byte; only this store of it is known.
	reinterpret_cast<char *>(this)[0x30] = 1;
}

// FUNCTION: STARFLEETOP 0x0051b713
void tAITractorOfficer::vfunction7()
{
	// MATCH-ONLY: the flag that vfunction6 sets, not declared yet (see there).
	reinterpret_cast<char *>(this)[0x30] = 0;
}

// FUNCTION: STARFLEETOP 0x0051bc19
float tAITractorOfficer::vfunction6_for_tExtraEnergyRequest()
{
	// MATCH-ONLY: a member of this class at +0x24, not declared yet (see vfunction6).
	// HYPOTHESIS: a float, as this slot returns it.
	return *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x24);
}
