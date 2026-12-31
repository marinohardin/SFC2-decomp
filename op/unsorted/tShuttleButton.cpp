//	tShuttleButton.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#include "unsorted/tShuttleButton.h"
#include "unsorted/fn_004bf26c_owner.h"
#include "unsorted/tSFCRadio.h"
#include "unsorted/tShuttleBaySystem.h"

// FUNCTION: STARFLEETOP 0x004d6c35
tShuttleButton::tShuttleButton()
{
	field_18c = 0;
	field_184 = 0;
}

// FUNCTION: STARFLEETOP 0x004d6c5f
void tShuttleButton::vfunction48( int arg )
{
	field_70 = 0;
	field_17c = false;
	tVarImageBtn::vfunction48( arg );
}

// FUNCTION: STARFLEETOP 0x004d6cbb
void tShuttleButton::vfunction43( tPoint pt )
{
	if ( field_70 == 0 && field_184 != 0 )
	{
		if ( field_180 == 0 )
		{
			field_184->field_4c8 = field_188;
			if ( field_18c != 0 )
			{
				if ( field_188 > 0 && field_188 < 4 )
				{
					( (fn_004bf26c_owner*)field_18c )->fn_004bf26c( 1 );
					field_18c->vfunction41( 1 );
				}
				else
				{
					( (fn_004bf26c_owner*)field_18c )->fn_004bf26c( 4 );
					field_18c->vfunction41( field_184->field_4cc + 1 );
				}
			}
		}
		else if ( field_18c != 0 )
		{
			( (fn_004bf26c_owner*)field_18c )->fn_004bf26c( 5 );
			int index = field_184->vfunction122( field_188 - 5 ) + 1;
			if ( index > 0 )
				field_18c->vfunction41( index );
			else
				field_18c->fn_004bf1d1();
		}
		field_70 = 1;
	}
	else
		field_70 = 0;
	vfunction42();
	fn_0045f4c2();
}
