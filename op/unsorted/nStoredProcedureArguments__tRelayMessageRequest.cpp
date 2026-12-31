//	unsorted/nStoredProcedureArguments__tRelayMessageRequest.cpp
//
//	The relay message request, with tMetaMessage's copy constructor next to it.

#include "unsorted/tMetaMessage.h"

#include "unsorted/tRelayMessageRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055f4c8
void fn_0055f4c8() { atexit( fn_004bd431 ); }






// FUNCTION: STARFLEETOP 0x0055f4d4
nStoredProcedureArguments::tRelayMessageRequest::tRelayMessageRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055f529
nStoredProcedureArguments::tRelayMessageRequest::tRelayMessageRequest( const tMetaMessage& message )
	: field_0c( message )
{
}

// FUNCTION: STARFLEETOP 0x0055f567
// HYPOTHESIS: the copy constructor (it copies the string with assign( other, 0, npos )).
tMetaMessage::tMetaMessage( const tMetaMessage& other )
	: nDataStore::tStreamable( other ), field_0c( other.field_0c ), field_1c( other.field_1c ), field_2c( other.field_2c ), field_30( other.field_30 ), field_34( other.field_34 )
{
}

// The compiler's own destructor of tMetaMessage and the deleting destructor in its vftable.
// FUNCTION: STARFLEETOP 0x0055f602 ??_GtMetaMessage@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0055f61e ??1tMetaMessage@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055f50d
// FUNCTION: STARFLEETOP 0x0055f664
nStoredProcedureArguments::tRelayMessageRequest::~tRelayMessageRequest()
{
}
