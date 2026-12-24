//	tAIDesignateTargetsCalcResult.h: tAIDesignateTargetsCalcResult, 0x28 bytes.
// Evidence:  class name from the exe's RTTI; original file unknown

#ifndef tAIDesignateTargetsCalcResult_h
#define tAIDesignateTargetsCalcResult_h 1

#include "unsorted/fn_0051cb7d_element.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tCalculationData.h"

#include <vector>

// HYPOTHESIS: the two members are an array of two vectors; their names are unknown.
// tAIManager's constructor (0x005224fd) builds one at +0x168c, after the dword it clears at
// +0x1688, and writes its next member at +0x16b4: 0x28 bytes, as the members give.
class tAIDesignateTargetsCalcResult : public tCalculationData
{
public:
	tAIDesignateTargetsCalcResult();
	tAIDesignateTargetsCalcResult(const std::vector<fn_0051cb7d_element>* targets);

	fn_005717f7_vector field_08[2];
};

typedef char tAIDesignateTargetsCalcResult_size_check[ sizeof( tAIDesignateTargetsCalcResult ) == 0x28 ? 1 : -1 ];

#endif // tAIDesignateTargetsCalcResult_h
