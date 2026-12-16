#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tEntityMgr.h"

// FUNCTION: STARFLEETOP 0x004aa3b1
bool tShuttleConvertToSuicide::vfunction3()
{
	if( tShuttleConversionBase::vfunction3() )
	{
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			tObject_0044715d_system *system = ship->field_0xad4->vfunction79();
			// HYPOTHESIS: an int count at +0xf0 of the system; its class has no shared declaration.
			if( system )
				return *(int *)((char *)system + 0xf0) > 0;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004aa3f3
bool tShuttleConvertToSuicide::vfunction4()
{
	if( vfunction3() )
	{
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			tObject_0044715d_system *system = ship->field_0xad4->vfunction79();
			if( system )
			{
				fn_0043d192( system );
				return tShuttleConversionBase::vfunction4();
			}
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004aa436
void tShuttleConvertToSuicide::vfunction5()
{
	if( !field_14 )
	{
		tShuttleConversionBase::vfunction5();
		tObject_0042496f *ship = (tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f( field_0c );
		if( ship )
		{
			tObject_0044715d_system *system = ship->field_0xad4->vfunction79();
			if( system )
				fn_0043d1b6( system );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004aa470
// FUNCTION: STARFLEETOP 0x004aa48c
tShuttleConvertToSuicide::~tShuttleConvertToSuicide()
{
}
