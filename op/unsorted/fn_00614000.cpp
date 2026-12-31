// Unit:      unsorted/fn_00614000.cpp
// Functions: 0x006140e0 to 0x00614f10, 31 in op/UNITS.tsv; those from 0x00614210 on are in
//            unsorted/fn_00614210.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00613f80_Target.h"
#define fn_006141b0_class_RECORD	// MATCH-ONLY: for 0x00614120
#include "unsorted/fn_006141b0_class.h"

// FUNCTION: STARFLEETOP 0x006140e0
fn_00613f80_Target::~fn_00613f80_Target()
{
	if ( m50 )
	{
		if ( m30 )
		{
			delete m30;
			m30 = 0;
		}
		if ( m34 )
		{
			delete m34;
			m34 = 0;
		}
		m50 = false;
	}
}

// FUNCTION: STARFLEETOP 0x00614120
fn_006141b0_class::fn_006141b0_class()
	: m00( 0 )
{
}

// FUNCTION: STARFLEETOP 0x006141b0
fn_006141b0_class::~fn_006141b0_class()
{
}
