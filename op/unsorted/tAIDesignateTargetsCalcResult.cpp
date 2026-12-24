// Unit:      unsorted/tAIDesignateTargetsCalcResult.cpp
// Functions: 0x00521c58 to 0x00521cfb, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005717f7_vector.h"

// tCalculationData and tAIDesignateTargetsCalcResult are in their headers; empty lines keep the
// line numbers.
#include "unsorted/tAIDesignateTargetsCalcResult.h"


















// FUNCTION: STARFLEETOP 0x00521c58
tAIDesignateTargetsCalcResult::tAIDesignateTargetsCalcResult()
	: tCalculationData(2)
{
}

// The original declares no destructor: the one at 0x00521cbc stores no vtable pointer, as only
// VC6's implicit destructor does. Its scalar deleting destructor (0x00521ca0) builds from the same
// declarations but is left unclaimed: with no destructor definition there is nothing to stack on.

// FUNCTION: STARFLEETOP 0x00521cbc ??1tAIDesignateTargetsCalcResult@@UAE@XZ

// HYPOTHESIS: the argument points at two vectors of 0x1a0-byte elements, one for each member, and the
// unnamed callee 0x0051cb7d is the library vector's range assign. The relocation to the vector's
// default constructor closure (0x0052132e) differs only in name, as in 0x00521c58.
// FUNCTION: STARFLEETOP 0x00521cfb
tAIDesignateTargetsCalcResult::tAIDesignateTargetsCalcResult(const std::vector<fn_0051cb7d_element>* targets)
	: tCalculationData(2)
{
	// MATCH-ONLY: the library vector that the fn_005717f7_vector members stand for.
	for (int i = 0; i < 2; i++)
		((std::vector<fn_0051cb7d_element>*)&field_08[i])->assign(targets[i].begin(), targets[i].end());
}
