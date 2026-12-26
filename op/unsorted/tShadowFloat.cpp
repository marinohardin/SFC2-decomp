//	tShadowFloat.cpp: tShadowFloat (RTTI, vtable 0x007a0e44); original file unknown.

#include "unsorted/tShadowValues.h"

// MATCH-ONLY: never called; makes this unit emit the inline constructor claimed at 0x004a03bc in
// unsorted/tShadowValues.h; not a function of the original.
#pragma inline_depth( 0 )
tShadowFloat *fn_emit_004a03bc()
{
	return new tShadowFloat;
}
#pragma inline_depth()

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
