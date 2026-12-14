//	nStoredProcedureArguments__tChooseMissionRequest__tChooseMissionResponse.cpp
//
//	The response to a choose mission request (original file unknown).
//
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"

// The constructor 0x0054fd38 (unclaimed). Its definition is what makes this unit emit the
// class's vtable and implicit destructor.
// HYPOTHESIS: the body, from the header's notes; tResponse's argument type is not known.
nStoredProcedureArguments::tChooseMissionRequest::tChooseMissionResponse::tChooseMissionResponse( const tChooseMissionRequest* pRequest )
	: nSwitch::tResponse( (int32) pRequest ),
	  field_10( -1 ),
	  field_24( true )
{
}

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054fd98 ??1tChooseMissionResponse@tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ
