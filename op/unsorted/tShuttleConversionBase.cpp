#include "unsorted/tShuttleConversionBase.h"

// HYPOTHESIS: the conversion time (the class header records 2.0); the constructor loads it from 0x007a11d8.
extern float g_007a11d8;

// FUNCTION: STARFLEETOP 0x004a9f83
tShuttleConversionBase::tShuttleConversionBase( tEntity *pEntity, long n )
{
	field_0c = pEntity->fID;
	field_08 = n;
	field_10 = g_007a11d8;
	field_14 = 0;
	field_16 = 0;
}

// FUNCTION: STARFLEETOP 0x004a9fb1
unsigned short tShuttleConversionBase::vfunction9()
{
	return field_16;
}

// FUNCTION: STARFLEETOP 0x004a9fb6
// FUNCTION: STARFLEETOP 0x004a9fd2
tShuttleConversionBase::~tShuttleConversionBase()
{
}

// FUNCTION: STARFLEETOP 0x004a9fd9
bool tShuttleConversionBase::vfunction3()
{
	// MATCH-ONLY: the two locals; passing the members directly pushes them from memory.
	long n = field_08;
	tID id = field_0c;
	return fn_004a9f1d( id, n ) > 0;
}

// FUNCTION: STARFLEETOP 0x004a9ff2
bool tShuttleConversionBase::vfunction4()
{
	return fn_004aa000( field_0c, field_08 );
}

// FUNCTION: STARFLEETOP 0x004aa0d1
void tShuttleConversionBase::vfunction5()
{
	if( !field_14 )
	{
		fn_004aa0ed( field_0c, field_08 );
		field_14 = 1;
	}
}
