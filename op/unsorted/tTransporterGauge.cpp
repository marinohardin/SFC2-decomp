// Unit:      unsorted/tTransporterGauge.cpp
// Functions: 0x004c4a1a to 0x004c4c2a, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTransporterGauge.h"
#include "unsorted/tSurface.h"

// HYPOTHESIS: a float constant in the original's read-only data; 0x004c4a6e draws no share below it.
extern float g_007a166c;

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

// FUNCTION: STARFLEETOP 0x004c4a6e
void tTransporterGauge::vfunction8( const tRect *area )
{
	if ( field_70 == 0 || field_14 == 0 || area == 0 )
		return;

	tObjBase::vfunction8( area );

	if ( field_188 )
	{
		float value = field_184;
		tRect r( field_34 );
		float share;
		if ( value < g_007a166c )
			share = 0.0f;
		else
		{
			float max = field_180;
			share = max / value;
		}
		r.top = r.bottom - share * field_17c;
		r.mClip( area );
		field_14->fn_00675280( field_188, field_3C.x, field_3C.y, &r, 0, 1 );
	}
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
