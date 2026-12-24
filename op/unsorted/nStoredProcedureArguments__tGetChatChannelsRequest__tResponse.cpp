#include "unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x005c864b
tGetChatChannelsRequest::tResponse::tResponse() :
	nSwitch::tResponse( 0 )
{
}

// The compiler's own destructor: it stores no vftable and has no source line.
// FUNCTION: STARFLEETOP 0x005c86a0 ??1tResponse@tGetChatChannelsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005c86e4
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x005c86a0, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
tGetChatChannelsRequest::tResponse* tGetChatChannelsRequest::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
