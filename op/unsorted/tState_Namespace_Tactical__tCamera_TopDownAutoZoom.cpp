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

// FUNCTION: STARFLEETOP 0x004ae39a
void tCamera_TopDownAutoZoom::vfunction6( float arg1 )
{
	if( field_04 == 1 )
		return;

	if( field_14 >= 50.0f && field_14 < 100.0f )
		arg1 *= 2.0f;
	else if( field_14 >= 100.0f && field_14 < 300.0f )
		arg1 *= 4.0f;
	else if( field_14 >= 300.0f && field_14 < 600.0f )
		arg1 *= 8.0f;
	if( field_14 >= 600.0f )
		arg1 *= 16.0f;

	float zoom = field_14 + arg1;
	if( arg1 > 0.0f )
	{
		if( zoom > 8050.0f )
			zoom = 8050.0f;
	}
	else if( arg1 < 0.0f )
	{
		if( zoom < 10.0f )
			zoom = 10.0f;
		if( field_18 && zoom < field_1c )
			zoom = field_1c;
	}
	field_14 = zoom;
}

}
