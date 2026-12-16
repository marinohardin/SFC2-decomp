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

// FUNCTION: STARFLEETOP 0x0050b1a0
void tScrollText_Base::vfunction5( char* group, long index, long param_3, float delay )
{
	if ( delay > 0.0f && !vfunction13( delay, group, index ) )
		return;

	tStringGroupTag groupTag( group );
	tString text( groupTag.mGetString( index ) );
	vfunction8( text.mWideStr(), param_3 );
}

// FUNCTION: STARFLEETOP 0x0050b470
// FUNCTION: STARFLEETOP 0x0050b469
tScrollText_Base::~tScrollText_Base()
{
}
