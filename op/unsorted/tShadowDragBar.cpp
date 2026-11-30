//	tShadowDragBar.cpp: tShadowDragBar (RTTI, vtable 0x007a0e34); original file unknown.

#include "unsorted/tShadowValues.h"

// FUNCTION: STARFLEETOP 0x004a685f
void tShadowDragBar::vfunction1( long param_1 )
{
	if ( param_1 == 3 )
	{
		tMinMaxFloat *value = dynamic_cast< tMinMaxFloat * >( field_0x4 );
		if ( value && m08 )
		{
			m08->vfunction3( value->m18 );
		}
	}
}
