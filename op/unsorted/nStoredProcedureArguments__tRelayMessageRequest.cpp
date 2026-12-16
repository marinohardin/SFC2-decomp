//	unsorted/nStoredProcedureArguments__tRelayMessageRequest.cpp
//
//	tMetaMessage's copy constructor and destructor, next to the relay message request.

#include "unsorted/tMetaMessage.h"

// FUNCTION: STARFLEETOP 0x0055f567
// HYPOTHESIS: the copy constructor (it copies the string with assign( other, 0, npos )).
tMetaMessage::tMetaMessage( const tMetaMessage& other )
	: nDataStore::tStreamable( other ), field_0c( other.field_0c ), field_1c( other.field_1c ), field_2c( other.field_2c ), field_30( other.field_30 ), field_34( other.field_34 )
{
}
