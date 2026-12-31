// Unit:      unsorted/nStoredProcedureArguments__tServerInfoRequest.cpp

#include "unsorted/nStoredProcedureArguments__tServerInfoRequest.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055fe57
void fn_0055fe57() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055fe63
tServerInfoRequest::tServerInfoRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055fe77
tServerInfoRequest* tServerInfoRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tServerInfoRequest::~tServerInfoRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0055fe93
tServerInfoRequest::~tServerInfoRequest()
{
}

}
