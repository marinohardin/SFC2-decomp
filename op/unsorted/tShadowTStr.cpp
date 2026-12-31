//	tShadowTStr.cpp: tShadowTStr (RTTI, vtable 0x007a0dbc); original file unknown.

#include "unsorted/tShadowValues.h"
#include "unsorted/fn_004D3143.h"

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// MATCH-ONLY: never called; makes this unit emit the inline constructor claimed at 0x004a03cd in
// unsorted/tShadowValues.h; not a function of the original.
#pragma inline_depth( 0 )
tShadowTStr *fn_emit_004a03cd()
{
	return new tShadowTStr;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x004a03de
void tShadowTStr::vfunction3( const char *param_1 )
{
	strcpy( m08, param_1 );
}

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
