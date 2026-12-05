// Unit:      unsorted/tAIDesignateTargetsCalcResult.cpp
// Functions: 0x00521c58 to 0x00521cfb, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: tCalculationData has one four-byte member after its vtable pointer; its name and
// type are unknown.
class tCalculationData
{
public:
	tCalculationData();
	virtual ~tCalculationData();

	long field_04;
};

// HYPOTHESIS: the two members are an array of two pointer vectors; their names are unknown.
class tAIDesignateTargetsCalcResult : public tCalculationData
{
public:
	tAIDesignateTargetsCalcResult();

	fn_005717f7_vector field_08[2];
};

// HYPOTHESIS: the body of the constructor at 0x00521c58, which is not rebuilt yet (unclaimed).
tAIDesignateTargetsCalcResult::tAIDesignateTargetsCalcResult()
{
}

// The original declares no destructor: the one at 0x00521cbc stores no vtable pointer, as only
// VC6's implicit destructor does. Its scalar deleting destructor (0x00521ca0) builds from the same
// declarations but is left unclaimed: with no destructor definition there is nothing to stack on.

// FUNCTION: STARFLEETOP 0x00521cbc ??1tAIDesignateTargetsCalcResult@@UAE@XZ
