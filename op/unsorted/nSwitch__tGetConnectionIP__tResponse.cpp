#include <string>
#include "unsorted/nSwitch__tRequestWithResponse.h"

// The class is in unsorted/nSwitch__tGetConnectionIP.h; empty lines keep the line numbers.
#include "unsorted/nSwitch__tGetConnectionIP.h"





















// The implicit destructor, which the constructor below makes the compiler emit.
// FUNCTION: STARFLEETOP 0x007147a0 ??1tResponse@tGetConnectionIP@nSwitch@@UAE@XZ


// FUNCTION: STARFLEETOP 0x00726160
nSwitch::tGetConnectionIP::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x007261a0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x007147a0, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
nSwitch::tGetConnectionIP::tResponse* nSwitch::tGetConnectionIP::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
