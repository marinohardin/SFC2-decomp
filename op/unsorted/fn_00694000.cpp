// Unit:      unsorted/fn_00694000.cpp
// Functions: 0x00694130 to 0x006942f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The class is in unsorted/fn_006942d0_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_006942d0_owner.h"
// tStageBase's further slots are declared on tMainStage (unsorted/tUIStage.h).
#include "unsorted/tUIStage.h"

// FUNCTION: STARFLEETOP 0x00694130
void tStageBase::fn_00694130()
{
	vfunction30();
	( (tMainStage *)this )->vfunction42();
	( (tMainStage *)this )->vfunction44( 0 );
}


// FUNCTION: STARFLEETOP 0x006942d0
void fn_006942d0_owner::fn_006942d0()
{
	while( m_0c != 0 )
	{
		fn_00694290( m_0c );
	}
}
