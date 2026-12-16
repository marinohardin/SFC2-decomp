#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tEntityMgr.h"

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
