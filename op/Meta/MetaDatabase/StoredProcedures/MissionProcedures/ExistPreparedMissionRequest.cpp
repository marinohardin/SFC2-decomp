//	ExistPreparedMissionRequest.cpp
//
//	The request that asks whether a character has prepared missions, and its response.
//
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tExistPreparedMissionRequest.h"
#include "unsorted/nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055079d
void fn_0055079d() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x005507a9
nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::tExistPreparedMissionResponse( int32 param_1 )
	: tResponse( param_1 ), field_10( false )
{
}
// MATCH-ONLY: the cast names the base's StreamOut, whose body the linker shares with
// tDateAndTime's, by the name the symbol table has for it.
// FUNCTION: STARFLEETOP 0x005507c5
void nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::fn_005507c5( nDataStore::tOutput& output ) const
{
	((const tDateAndTime*)this)->tDateAndTime::StreamOut( output );
	output << field_10;
}

// FUNCTION: STARFLEETOP 0x005507f0
void nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse::fn_005507f0( nDataStore::tInput& input )
{
	this->tResponse::StreamIn( input );
	field_10 = input.Get() != 0;
}

// FUNCTION: STARFLEETOP 0x00550811
nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionRequest()
{
	fObjectVersion = 0;
}
// FUNCTION: STARFLEETOP 0x0055084c ??_GtExistPreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00550868 ??1tExistPreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055089d
nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID id, bool flag )
	: tRequestWithResponse( replyAddress, param_2 ), fKey( id ), fFlag( flag )
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00550923
void nStoredProcedureArguments::tExistPreparedMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << fKey << fFlag;
}

// FUNCTION: STARFLEETOP 0x0055095b
void nStoredProcedureArguments::tExistPreparedMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 0;
	if( c != 0 )
	{
#line 111
		validate( 0 );
	}
	else
	{
		fFlag = ( input >> fKey ).Get() != 0;
	}
}
