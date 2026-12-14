//	tDragBar.cpp: members of tDragBar.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tDragBar.h"
#include "unsorted/tValueBase.h"

// FUNCTION: STARFLEETOP 0x004bf915
void tDragBar::vfunction50()
{
	tMinMaxFloat *value = dynamic_cast<tMinMaxFloat *>( field_0x4 );
	if (value)
	{
		vfunction56( value->get_m20() );
		vfunction57( value->get_m1c() );
		vfunction51( *value );
	}
}
