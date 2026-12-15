//	nStoredProcedureArguments__tChooseMissionRequest__tChooseMissionResponse.cpp
//
//	The response to a choose mission request (original file unknown).
//
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"

using namespace nStoredProcedureArguments;

// The constructor's definition is what makes this unit emit the class's vtable and implicit
// destructor.
// HYPOTHESIS: tResponse's argument type is not known.
// FUNCTION: STARFLEETOP 0x0054fd38
tChooseMissionRequest::tChooseMissionResponse::tChooseMissionResponse( const tChooseMissionRequest* pRequest )
	: nSwitch::tResponse( (int32) pRequest ),
	  field_10( -1 ),
	  field_24( true )
{
}

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054fd98 ??1tChooseMissionResponse@tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ

// HYPOTHESIS: the parameters' names and meanings; the last is the request answered, as above.
// FUNCTION: STARFLEETOP 0x0054fdcd
tChooseMissionRequest::tChooseMissionResponse::tChooseMissionResponse( int32u param_1, nDatabase::tID id, bool flag, const tChooseMissionRequest* pRequest )
	: nSwitch::tResponse( (int32) pRequest ),
	  field_10( param_1 ),
	  field_14( id ),
	  field_24( flag )
{
}
