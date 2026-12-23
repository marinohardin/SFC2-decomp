//	tEntityConnector.cpp: tEntityConnector, a connector (RTTI: base tConnector).
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tEntityConnector.h"

// FUNCTION: STARFLEETOP 0x004960ba
tEntityConnector::tEntityConnector()
	: field_1c0( 0 )
{
	for( int i = 0; i < 6; i++ )
	{
		field_1a8[i] = 0;
		field_28[i] = fn_004961be( 0 );
	}
}

// The body is empty in source: the compiler destroys the six values at +0x28 and calls
// ~tConnector (0x00671710) from it.
// FUNCTION: STARFLEETOP 0x0049615d
// FUNCTION: STARFLEETOP 0x00496179
tEntityConnector::~tEntityConnector()
{
}
