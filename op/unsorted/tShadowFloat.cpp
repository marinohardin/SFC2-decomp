//	tShadowFloat.cpp: tShadowFloat (RTTI, vtable 0x007a0e44); original file unknown.

#include "unsorted/tShadowValues.h"

// FUNCTION: STARFLEETOP 0x004a67fb
void tShadowFloat::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tMinMaxFloat *value = dynamic_cast< tMinMaxFloat * >( field_0x4 );
		if ( value && m08 )
		{
			m08->vfunction5( value->m20 );
			m08->vfunction4( value->m1c );
			m08->vfunction3( value->m18 );
		}
		break;
	}
}
