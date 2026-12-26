// Unit:      unsorted/nStoredProcedureArguments__tServerInfoRequest.cpp

#include "unsorted/nStoredProcedureArguments__tServerInfoRequest.h"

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
