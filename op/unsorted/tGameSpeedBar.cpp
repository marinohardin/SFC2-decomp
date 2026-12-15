//	tGameSpeedBar.cpp: members of tGameSpeedBar.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tGameSpeedBar.h"

// FUNCTION: STARFLEETOP 0x004c025f
void tGameSpeedBar::vfunction49()
{
	// The speed is a whole number, at least 1.
	field_114 = (long)( field_114 + 0.5 );
	if ( field_114 < 1.0f )
		field_114 = 1.0f;
	tDragBar::vfunction49();
	tValue< long > *speed = &field_124;
	speed->vfunction2( (long)field_114 );
}
