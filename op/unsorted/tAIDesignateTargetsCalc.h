//	tAIDesignateTargetsCalc.h: tAIDesignateTargetsCalc, the calculation that designates targets.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#ifndef tAIDesignateTargetsCalc_h
#define tAIDesignateTargetsCalc_h 1

#include <list>

#include "unsorted/tAICalculation.h"
#include "unsorted/tAIUnitData.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the members' names and element types are not recovered.
class tAIDesignateTargetsCalc : public tAICalculation
{
public:
	// HYPOTHESIS: one pair of unit ids in a target list.
	struct TargetPair
	{
		int field_0;
		int field_4;
	};
	// HYPOTHESIS: the 0x1a0-byte element of the two result vectors (0x00521e11 appends one).
	struct TargetList
	{
		TargetPair field_0[0x32];
		int field_190;
		float field_194[2];
		float field_19c;

		TargetList() : field_190( 0 ) {}

		void Append( int a, int b )
		{
			if( field_190 < 0x32 )
			{
				field_0[field_190].field_0 = a;
				field_0[field_190].field_4 = b;
				field_190++;
			}
		}
	};

	tAIDesignateTargetsCalc( const tAIUnitData& param_1, char param_2 );
	virtual ~tAIDesignateTargetsCalc();
	virtual void vfunction6();
	virtual void vfunction7();
	// HYPOTHESIS: 0x00521549; the types of the three leading numbers, the last parameter and the
	// return value are not recovered.
	void fn_00521549( long param_1, long param_2, long param_3, tAIUnitData::IdList* param_4,
		tAIUnitData::CommandList* param_5, tAIUnitData::IdList* param_6,
		tAIUnitData::CommandList* param_7, tAIUnitData::tList* param_8,
		fn_005717f7_vector* param_9, long param_10 );

	tAIUnitData field_28;
	long field_1498;
	// HYPOTHESIS: the element is one word; std::list<void*>, whose destructor is this one's body
	// (0x00521dd9), is written out in unsorted/fn_00521D73.cpp.
	struct tListItem { void* field_00; };
	std::list<tListItem> field_149c[2];
	long field_14b4;
	float field_14b8;
	float field_14bc;
	long field_14c0[0x32];
	// 0x00521041 copies the unit data's +0x146c here.
	long field_1588;
};

#endif	// tAIDesignateTargetsCalc_h
