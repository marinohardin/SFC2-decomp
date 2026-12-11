#include "unsorted/tRegisteredAudioType.h"

// FUNCTION: STARFLEETOP 0x0066bdf0
tRegisteredAudioType::~tRegisteredAudioType( void )
{
	if ( field_0x0 )
	{
		delete [] field_0x0;
		field_0x0 = 0;
	}
}
