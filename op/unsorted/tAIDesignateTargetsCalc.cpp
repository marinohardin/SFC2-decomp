// Unit:      unsorted/tAIDesignateTargetsCalc.cpp
// Functions: 0x00520f26 to 0x00521149, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

#include "unsorted/tAICalculation.h"
#include "unsorted/tAIUnitData.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00521b98_owner.h"

// HYPOTHESIS: the members' names and element types are not recovered.
class tAIDesignateTargetsCalc : public tAICalculation
{
public:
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
	std::list<void*> field_149c[2];
	long field_14b4;
	float field_14b8;
	float field_14bc;
	long field_14c0[0x32];
	// 0x00521041 copies the unit data's +0x146c here.
	long field_1588;
};

// FUNCTION: STARFLEETOP 0x00520f26
tAIDesignateTargetsCalc::tAIDesignateTargetsCalc( const tAIUnitData& param_1, char param_2 )
	: tAICalculation( param_2, 2 ), field_28( param_1 ), field_1498( 0 ), field_14b4( 0 ),
	  field_14b8( 0.0f ), field_14bc( 0.0f )
{
	for( int i = 0; i < 0x32; i++ )
		field_14c0[i] = 0;
}

// FUNCTION: STARFLEETOP 0x00521041
void tAIDesignateTargetsCalc::vfunction6()
{
	field_1588 = field_28.field_146c;

	fn_005717f7_vector targets;

	while( field_28.field_c8c[0].Count() > 3 )
		field_28.field_c8c[0].RemoveLast();
	while( field_28.field_c8c[1].Count() > 3 )
		field_28.field_c8c[1].RemoveLast();
	int limit = 6 - field_28.field_c8c[0].Count();
	while( field_28.field_e24[1].Count() > limit )
		field_28.field_e24[1].RemoveLast();
	limit = 6 - field_28.field_c8c[1].Count();
	while( field_28.field_e24[0].Count() > limit )
		field_28.field_e24[0].RemoveLast();

	fn_00521549( 0, 0, 1, &field_28.field_c8c[0], &field_28.field_e24[0], &field_28.field_c8c[1],
		&field_28.field_e24[1], &field_28.field_8, &targets, 0 );
	// HYPOTHESIS: 0x00521b98 is a member of this class that takes the list at +0x149c; it is
	// claimed on a class of its own.
	( (fn_00521b98_owner*)this )->fn_00521b98( (fn_00521b98_owner*)&field_149c[0] );
}
