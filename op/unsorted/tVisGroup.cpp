// tVisGroup.cpp: the class declaration only; the functions are written one at a time.

#include "unsorted/tVisGroup.h"

// FUNCTION: STARFLEETOP 0x0067da80
tVisGroup::tVisGroup()
{
	field_40 |= 8;
}

// FUNCTION: STARFLEETOP 0x0067dba0
// FUNCTION: STARFLEETOP 0x0067dc30
tVisGroup::~tVisGroup()
{
}

// FUNCTION: STARFLEETOP 0x0067dcf0
void tVisGroup::vfunction40()
{
	field_68.fn_0067f090( this, 0, 0 );
}

// FUNCTION: STARFLEETOP 0x0067dd00
bool tVisGroup::vfunction31( c_tListBox_Base_Event *event )
{
	if ( event->field_00 == 0x15 )
	{
		if ( field_68.fn_0067f010( this, &event->field_04 ) )
			return true;
	}
	return tObjBase::vfunction31( event );
}
