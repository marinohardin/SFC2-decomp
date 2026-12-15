// Unit:      unsorted/tTransporterGauge.cpp
// Functions: 0x004c4a1a to 0x004c4c2a, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTransporterGauge.h"

// FUNCTION: STARFLEETOP 0x004c4a1a
tTransporterGauge::tTransporterGauge()
{
	field_188 = 0;
}

// MATCH-ONLY: empty body; the 21 original bytes are only the vtable store and base destructor call, exact
// FUNCTION: STARFLEETOP 0x004c4a3d
// MATCH-ONLY: empty body; the 21 original bytes are only the vtable store and base destructor call, exact
// FUNCTION: STARFLEETOP 0x004c4a59
tTransporterGauge::~tTransporterGauge()
{
}

// FUNCTION: STARFLEETOP 0x004c4c07
void tTransporterGauge::vfunction48( float value )
{
	if ( value != field_180 )
	{
		field_180 = value;
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004c4c2a
void tTransporterGauge::vfunction49( float value )
{
	if ( value != field_184 )
	{
		field_184 = value;
		fn_0045f4c2();
	}
}
