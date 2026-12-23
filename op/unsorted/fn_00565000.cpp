#include <vector>
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: a reduced declaration of unsorted/fn_0054B3B5.cpp's vector, for its destructor.
class fn_0054b3b5_Vec
{
public:
	void fn_0054b3b5();
};

// MATCH-ONLY: the destructor is called by the name 0x0054b3b5 is claimed under; VC6 would
// otherwise emit a copy of it here.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00565053
tAllMetaMapHexesRequest::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// The implicit destructor of tResponse.
// FUNCTION: STARFLEETOP 0x0056507c ??1tResponse@tAllMetaMapHexesRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005650b1
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x0056507c, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
tAllMetaMapHexesRequest::tResponse* tAllMetaMapHexesRequest::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
