//	tShadowGaugeStr.cpp: tShadowGaugeStr (RTTI, vtable 0x007a0e20); original file unknown.

#include "unsorted/tShadowValues.h"
#include "unsorted/fn_004D3143.h"

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x004a03f0
void tShadowGaugeStr::vfunction4( const char *param_1 )
{
	strcpy( m0c, param_1 );
}

// FUNCTION: STARFLEETOP 0x004a6a96
void tShadowGaugeStr::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		tMinMaxFloat *value = dynamic_cast< tMinMaxFloat * >( field_0x4 );
		if ( value )
		{
			if ( m08 )
			{
				m08->vfunction5( value->m20 );
				m08->vfunction4( value->m1c );
				m08->vfunction3( value->m18 );
			}
			if ( m0c )
			{
				tString text;
				float number = *value;
				long whole = (long)number;
				text.mAppendInt32s( whole, 1 );
				number = ( number - whole ) * 10.0f;
				text += (iBasicStringElement)'.';
				text.mAppendInt32s( (long)number, 1 );
				fn_004d3179( m0c, text );
			}
		}
		break;
	}
}
