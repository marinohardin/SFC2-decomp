//	tShuttleButton.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#include "unsorted/tShuttleButton.h"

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
