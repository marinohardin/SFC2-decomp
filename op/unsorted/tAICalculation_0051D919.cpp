// Unit:      unsorted/tAICalculation_0051D919.cpp
// Functions: 0x0051d919 to 0x0051d919, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICalculation.h"

// HYPOTHESIS: parameter names and types are not recovered.
// FUNCTION: STARFLEETOP 0x0051d919
tAICalculation::tAICalculation( char param_1, long param_2 )
	: field_08( param_2 ),
	  field_0c( param_1 ),
	  field_18( 0.0 ),
	  field_0d( false ),
	  field_0e( false )
{
	fn_0051d9ba( 2 );
}

// The base's destructor. The constructor's unwind table refers to it, and this unit's copy of the
// deleting destructor at 0x0051d97a holds its body.
// MATCH-ONLY: `inline`, so that the deleting destructor inlines it.
// FUNCTION: STARFLEETOP 0x0051d969
inline tClientThread::~tClientThread( void )
{
}

// FUNCTION: STARFLEETOP 0x0051d97a ??_GtClientThread@@UAEPAXI@Z
