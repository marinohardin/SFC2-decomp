// Unit:      unsorted/tAIDesignateTargetsCalc.cpp
// Functions: 0x00520f26 to 0x00521149, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

#include "unsorted/tAICalculation.h"
#include "unsorted/tAIUnitData.h"

// HYPOTHESIS: the members' names and element types are not recovered.
class tAIDesignateTargetsCalc : public tAICalculation
{
public:
	tAIDesignateTargetsCalc( long param_1, char param_2 );
	virtual ~tAIDesignateTargetsCalc();
	virtual void vfunction6();
	virtual void vfunction7();

	tAIUnitData field_28;
	long field_1498;
	std::list<void*> field_149c[2];
	long field_14b4;
	float field_14b8;
	float field_14bc;
	long field_14c0[0x32];
};

// FUNCTION: STARFLEETOP 0x00520f26
tAIDesignateTargetsCalc::tAIDesignateTargetsCalc( long param_1, char param_2 )
	: tAICalculation( param_2, 2 ), field_28( param_1 ), field_1498( 0 ), field_14b4( 0 ),
	  field_14b8( 0.0f ), field_14bc( 0.0f )
{
	for( int i = 0; i < 0x32; i++ )
		field_14c0[i] = 0;
}
