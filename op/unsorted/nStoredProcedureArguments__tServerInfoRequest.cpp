// Unit:      unsorted/nStoredProcedureArguments__tServerInfoRequest.cpp

#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments
{

// Name from the exe's RTTI. Only what the deleting destructor needs is declared.
class tServerInfoRequest : public nSwitch::tRequestWithResponse
{
public:
	virtual ~tServerInfoRequest();
	tServerInfoRequest* scalar_deleting_destructor( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0055fe77
tServerInfoRequest* tServerInfoRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tServerInfoRequest::~tServerInfoRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

}
