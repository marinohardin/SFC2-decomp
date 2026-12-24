#include "unsorted/nStoredProcedureArguments__tMetaMapSizeRequest.h"
#include "unsorted/tMetaLocationSpec.h"
#line 2

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00529a75
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own is
// called (the original reaches the linker's folded copy of tStreamable's, 0x00480672, which
// the harness knows under that name, so the one relocation scores as a mismatch), then the
// object is deleted when bit 0 of the flag is set.
tMetaMapSizeRequest::tResponse* tMetaMapSizeRequest::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	((tMetaLocationSpec*)this)->tMetaLocationSpec::~tMetaLocationSpec();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
