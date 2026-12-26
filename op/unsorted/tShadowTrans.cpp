//	tShadowTrans.cpp: tShadowTrans (RTTI, vtable 0x007a0ee8); original file unknown.

#include "unsorted/tShadowValues.h"

// MATCH-ONLY: never called; makes this unit emit the inline constructor claimed at 0x004a0471 in
// unsorted/tShadowValues.h; not a function of the original.
#pragma inline_depth( 0 )
tShadowTrans *fn_emit_004a0471()
{
	return new tShadowTrans;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x004a6c14
void tShadowTrans::fn_004a6c14( long param_1 )
{
	if ( m08.m00 != param_1 )
	{
		m08.m00 = param_1;
		if ( m18 )
		{
			m18->vfunction2( m08 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a6c3e
void tShadowTrans::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tMinMaxFloat *value = dynamic_cast< tMinMaxFloat * >( field_0x4 );
		if ( value )
		{
			m08.m0c = value->get_m20();
			m08.m08 = value->get_m1c();
			m08.m04 = *value;
			if ( m18 )
			{
				m18->vfunction2( m08 );
			}
		}
		break;
	}
}
