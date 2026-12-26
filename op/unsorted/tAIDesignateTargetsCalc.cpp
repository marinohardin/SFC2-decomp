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

#include "unsorted/tAIDesignateTargetsCalc.h"
// The class is in unsorted/tAIDesignateTargetsCalc.h; empty lines keep the line numbers.
#include "unsorted/fn_00521dd9_list.h"
#include "unsorted/fn_00522077_list.h"

// MATCH-ONLY: the node allocation the lists at +0x149c share (0x005220b1), called by the name it is
// claimed under.
template<> inline std::list<void*>::_Nodeptr std::list<void*>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	return (_Nodeptr)( (fn_00522077_list*)this )->fn_005220b1( (fn_00522077_node*)_Narg, (fn_00522077_node*)_Parg );
}








































// FUNCTION: STARFLEETOP 0x00520f26
tAIDesignateTargetsCalc::tAIDesignateTargetsCalc( const tAIUnitData& param_1, char param_2 )
	: tAICalculation( param_2, 2 ), field_28( param_1 ), field_1498( 0 ), field_14b4( 0 ),
	  field_14b8( 0.0f ), field_14bc( 0.0f )
{
	for( int i = 0; i < 0x32; i++ )
		field_14c0[i] = 0;
}

// The compiler's default constructor closure of the lists at +0x149c, which the constructor above
// passes to the vector constructor.
// FUNCTION: STARFLEETOP 0x00520fcd ??_F?$list@PAXV?$allocator@PAX@std@@@std@@QAEXXZ

// FUNCTION: STARFLEETOP 0x00520fb1
// FUNCTION: STARFLEETOP 0x00520fea
tAIDesignateTargetsCalc::~tAIDesignateTargetsCalc()
{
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
