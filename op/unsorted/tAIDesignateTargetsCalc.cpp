// Unit:      unsorted/tAIDesignateTargetsCalc.cpp
// Functions: 0x00520f26 to 0x00521149, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

#include "unsorted/tAICalculation.h"
#include "unsorted/tAIUnitData.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00521b98_owner.h"
#include "unsorted/fn_00521e11_owner.h"
#include "unsorted/fn_0096e7c8_Object.h"
#include "unsorted/tAIDesignateTargetsCalcResult.h"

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

// Only the name of the vector default constructor closure differs, as in 0x00521cfb: it is claimed
// at 0x0052132e (unsorted/fn_00521000.cpp), where the library matches name three other classes'.
// FUNCTION: STARFLEETOP 0x00521149
void tAIDesignateTargetsCalc::vfunction7()
{
	// HYPOTHESIS: two library vectors of TargetList; the destructor the linker folded them onto
	// (0x00571a7a) is claimed as fn_005717f7_vector's.
	fn_005717f7_vector results[2];

	for( fn_00521b98_node* node = ( (fn_00521b98_owner*)&field_149c[0] )->head->next;
		node != ( (fn_00521b98_owner*)&field_149c[0] )->head; node = node->next )
	{
		if( node->payload.field_24 == 0 )
		{
			TargetList own;
			for( int i = 0; i < 2; i++ )
				own.field_194[i] = ( &node->payload.field_1c )[i];
			own.field_19c = own.field_194[0] - own.field_194[1];
			fn_00521b98_payload::IndexPair* pair = node->payload.field_10;
			fn_00521b98_payload::IndexPair* end = node->payload.field_14;
			for( ; pair != end; pair++ )
			{
				int first = field_28.field_8.field_0[pair->field_0].field_4;
				int second = field_28.field_8.field_0[pair->field_4].field_4;
				own.Append( first, second );
			}
			( (fn_00521e11_owner*)&results[0] )->fn_00521e11( (int)&own );

			TargetList reply;
			for( i = 0; i < 2; i++ )
				reply.field_194[i] = ( &node->payload.field_1c )[i];
			reply.field_19c = reply.field_194[0] - reply.field_194[1];
			fn_00521b98_payload** best = node->payload.field_2c;
			float bestDiff = ( *best )->field_20 - ( *best )->field_1c;
			for( fn_00521b98_payload** it = best + 1; it != node->payload.field_30; it++ )
			{
				float diff = ( *it )->field_20 - ( *it )->field_1c;
				if( diff > bestDiff )
				{
					bestDiff = diff;
					best = it;
				}
			}
			for( pair = ( *best )->field_10; pair != ( *best )->field_14; pair++ )
			{
				int first = field_28.field_8.field_0[pair->field_0].field_4;
				int second = field_28.field_8.field_0[pair->field_4].field_4;
				reply.Append( first, second );
			}
			( (fn_00521e11_owner*)&results[1] )->fn_00521e11( (int)&reply );
		}
	}

	tAIDesignateTargetsCalcResult* result =
		new tAIDesignateTargetsCalcResult( (std::vector<fn_0051cb7d_element>*)results );
	bool taken = false;
	while( !taken )
	{
		taken = g_0096e7c8.fn_0051d75c( field_0c, 1, 1, result );
		if( !taken )
			fn_0051da47();
	}
}
