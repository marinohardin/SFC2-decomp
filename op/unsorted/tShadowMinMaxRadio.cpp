//	tShadowMinMaxRadio.cpp: tShadowMinMaxRadio (RTTI, vtable 0x007a0ddc); original file unknown.

#include "unsorted/tShadowValues.h"
#include "unsorted/fn_004D3143.h"

// The deleting destructor every shadow class shares.
// FUNCTION: STARFLEETOP 0x004a0402 ??_GtShadowMinMaxRadio@@UAEPAXI@Z

// MATCH-ONLY: never called; makes VC6 emit the vftable and with it the deleting destructor.
tShadowMinMaxRadio *fn_004a0402_use()
{
	return new tShadowMinMaxRadio;
}

// FUNCTION: STARFLEETOP 0x004a6b95
void tShadowMinMaxRadio::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tMinMaxInt *value = dynamic_cast< tMinMaxInt * >( field_0x4 );
		if ( value )
		{
			if ( ma0 )
			{
				ma0->vfunction4( value->m20 );
				ma0->vfunction3( value->m1c );
				ma0->vfunction2( value->m18 );
			}
			if ( m51 )
			{
				fn_004d3564( m08, m51, m9c + value->m18 );
			}
		}
		break;
	}
}
