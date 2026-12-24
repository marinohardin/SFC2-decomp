// Unit:      unsorted/fn_0050A3CD.cpp
// Functions: 0x0050a3cd to 0x0050a66f, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHUDText_SFC.h"

tBitmapFontEx* fn_005380e3( const char* name );
tBitmapFontEx* fn_005380dd();

namespace tState_Namespace_HUDText
{

// FUNCTION: STARFLEETOP 0x0050a3cd
bool tHUDText_SFC::fn_0050a3cd()
{
	if( !field_28 )
	{
		if( field_2c )
		{
			return true;
		}
		else
		{
			field_2c = fn_005380e3( "Arial8" );
			if( !field_2c )
			{
				field_2c = fn_005380dd();
				if( field_2c )
					field_2c->vfunction10();
			}
			if( field_2c )
			{
				field_28 = false;
				return true;
			}
			else
			{
				field_28 = true;
				return false;
			}
		}
	}
	else
	{
		return false;
	}
}

}
