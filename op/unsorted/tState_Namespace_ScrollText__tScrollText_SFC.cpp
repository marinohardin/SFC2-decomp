#include "unsorted/tState_Namespace_ScrollText__tScrollText_SFC.h"
#include "unsorted/tHUDText_SFC.h"

// FUNCTION: STARFLEETOP 0x0050b3dc
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction11( float param_1 )
{
	field_2c = param_1 * 0.04;
	vfunction12();
}

extern float g_008586d4;

// FUNCTION: STARFLEETOP 0x0050b3f1
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction12()
{
	field_28 = ( 50.0 - g_008586d4 ) * field_2c;
}

// FUNCTION: STARFLEETOP 0x0050b404
// FUNCTION: STARFLEETOP 0x0050b420
tState_Namespace_ScrollText::tScrollText_SFC::~tScrollText_SFC()
{
	if( field_40 )
		field_40->vfunction11();
	while( field_04 )
		// HYPOTHESIS: the linker folded this class's copy with tHUDText_SFC's (both use the
		// list at +0x4 and +0x8); the call names the one the symbol table has.
		( (tState_Namespace_HUDText::tHUDText_SFC*) this )->fn_0050b4d9();
}

// HYPOTHESIS: 0x005380e3 finds or makes the font of this name.
tBitmapFontEx* fn_005380e3( const char* name );
tBitmapFontEx* fn_005380dd();

// FUNCTION: STARFLEETOP 0x0050b48d
bool tState_Namespace_ScrollText::tScrollText_SFC::fn_0050b48d()
{
	if( !field_3c )
	{
		if( field_40 )
		{
			return true;
		}
		else
		{
			field_40 = fn_005380e3( "Arial8" );
			if( !field_40 )
			{
				field_40 = fn_005380dd();
				if( field_40 )
					field_40->vfunction10();
			}
			if( field_40 )
			{
				field_3c = false;
				return true;
			}
			else
			{
				field_3c = true;
				return false;
			}
		}
	}
	else
	{
		return false;
	}
}
