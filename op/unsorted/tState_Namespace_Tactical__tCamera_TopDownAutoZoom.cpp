#include "unsorted/tState_Tactical.h"

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004ae067
void tCamera_TopDownAutoZoom::vfunction2()
{
	field_0c = -1;
	field_08 = 0.0f;
	field_04 = 0;
	field_14 = 100.0f;
	field_10 = 0.0f;
	field_18 = false;
	field_28 = false;
	field_1c = 0.0f;
	field_20 = 0.0f;
	field_24 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004ae387
void tCamera_TopDownAutoZoom::vfunction4( float arg1 )
{
	if( field_28 )
		field_10 += arg1;
}

}
