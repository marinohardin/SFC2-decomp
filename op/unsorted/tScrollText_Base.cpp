#include "unsorted/tScrollText_Base.h"
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"

// FUNCTION: STARFLEETOP 0x0050b11d
void tScrollText_Base::vfunction6( char* tag, long param_2, float delay )
{
	if ( delay > 0.0f && !vfunction13( delay, tag, -1 ) )
		return;

	tStringTag stringTag( tag );
	tString text( stringTag.mGetString() );
	vfunction8( text.mWideStr(), param_2 );
}

// FUNCTION: STARFLEETOP 0x0050b470
// FUNCTION: STARFLEETOP 0x0050b469
tScrollText_Base::~tScrollText_Base()
{
}
