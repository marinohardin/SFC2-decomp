//	tShadowTStr.cpp: tShadowTStr (RTTI, vtable 0x007a0dbc); original file unknown.

#include "unsorted/tShadowValues.h"
#include "unsorted/fn_004D3143.h"

// FUNCTION: STARFLEETOP 0x004a6907
void tShadowTStr::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tValueI<tString> *value = dynamic_cast< tValueI<tString> * >( field_0x4 );
		if ( value && m08 )
		{
			fn_004d3179( m08, value->m18 );
		}
		break;
	}
}
