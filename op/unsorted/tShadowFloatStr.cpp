//	tShadowFloatStr.cpp: tShadowFloatStr (RTTI, vtable 0x007a0e00); original file unknown.

#include "unsorted/tShadowValues.h"
#include "unsorted/fn_004D3143.h"

// FUNCTION: STARFLEETOP 0x004a69cc
void tShadowFloatStr::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tValue<float> *value = dynamic_cast< tValue<float> * >( field_0x4 );
		if ( value && m08 )
		{
			tString text;
			float number = *value;
			long whole = (long)number;
			text.mAppendInt32s( whole, 1 );
			number = ( number - whole ) * 100.0f;
			text += (iBasicStringElement)'.';
			text.mAppendInt32s( (long)number, 1 );
			fn_004d3179( m08, text );
		}
		break;
	}
}
