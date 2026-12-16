#include "unsorted/tScrollBarButton.h"

// FUNCTION: STARFLEETOP 0x004c7eb4
void tScrollBarButton::vfunction30()
{
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	if ( field_180 && ( field_68 & 0x10 ) )
	{
		unsigned long now = fn_00672870();
		// HYPOTHESIS: a held button repeats after 500 ms, then steps every 100 ms.
		if ( now - field_17C >= 500 && now - field_180 >= 100 )
		{
			field_180 = now;
			((fn_004c7b45_Object *)this)->fn_004c7b45();	// HYPOTHESIS: 0x004c7b45 is a tScrollBarButton member
		}
	}
}

// FUNCTION: STARFLEETOP 0x004c803d
void tScrollBarButton::vfunction43( tPoint pt )
{
	tPushBtnBase::vfunction43( pt );
	field_180 = 0;
	field_17C = 0;
}
