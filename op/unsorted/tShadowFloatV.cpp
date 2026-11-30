//	tShadowFloatV.cpp: tShadowFloatV (RTTI, vtable 0x007a0e10); original file unknown.

#include "unsorted/tShadowValues.h"

// FUNCTION: STARFLEETOP 0x004a689d
void tShadowFloatV::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tValue<float> *value = dynamic_cast< tValue<float> * >( field_0x4 );
		if ( value && m08 )
		{
			*m08 = (float)*value;
		}
		break;
	}
}
