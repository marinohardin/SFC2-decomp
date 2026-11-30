//	tShadowIntStr.cpp: tShadowIntStr (RTTI, vtable 0x007a0dcc); original file unknown.

#include "unsorted/tShadowValues.h"
#include "unsorted/fn_004D3143.h"

// FUNCTION: STARFLEETOP 0x004a6949
void tShadowIntStr::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tValue<long> *value = dynamic_cast< tValue<long> * >( field_0x4 );
		if ( value && m08 )
		{
			tString text;
			text.mAppendInt32s( (long)*value, 1 );
			fn_004d3179( m08, text );
		}
		break;
	}
}
