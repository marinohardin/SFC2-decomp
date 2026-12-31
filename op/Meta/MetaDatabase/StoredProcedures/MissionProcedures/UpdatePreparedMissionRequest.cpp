//	UpdatePreparedMissionRequest.cpp
//
//	The request that updates a character's prepared missions, and its response.
//
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tUpdatePreparedMissionRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse.h"
#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055194d
void fn_0055194d() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x00551959
nStoredProcedureArguments::tUpdatePreparedMissionRequest::tUpdatePreparedMissionResponse::tUpdatePreparedMissionResponse( int32 result )
	: nSwitch::tResponse( result )
{
}

// The linker folded the identical deleting destructors of 15 response classes into this one, which
// the original's object holds for tUpdatePreparedMissionResponse (slot 0 of its vftable 0x007b14d4).
// It is claimed under the name the symbol table gives it.
// FUNCTION: STARFLEETOP 0x00551971
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
nStoredProcedureArguments::tTakeCensusRequest::tTakeCensusRequestResponse* nStoredProcedureArguments::tTakeCensusRequest::tTakeCensusRequestResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tTakeCensusRequestResponse::~tTakeCensusRequestResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0055198d
nStoredProcedureArguments::tUpdatePreparedMissionRequest::tUpdatePreparedMissionRequest()
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x005519c8 ??_GtUpdatePreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x005519e4 ??1tUpdatePreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00551a19
nStoredProcedureArguments::tUpdatePreparedMissionRequest::tUpdatePreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tPreparedMissions& param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), fData( param_3 )
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00551a84
void nStoredProcedureArguments::tUpdatePreparedMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 0;
	if( c != 0 )
	{
#line 102
		validate( 0 );
	}
	else
	{
		nDataStore::tStreamable* data = &fData;
		input >> *data;
	}
}
