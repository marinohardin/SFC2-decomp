//	GetPreparedMissionRequest.cpp
//
//	The request that reads a character's prepared missions, and its response.
//
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/GetPreparedMissionRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00550b42
void fn_00550b42() { atexit( fn_004bd431 ); }

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00550b4e
tGetPreparedMissionRequest::tGetPreparedMissionResponse::tGetPreparedMissionResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x00550b8a ??_GtGetPreparedMissionResponse@tGetPreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00550ba6 ??1tGetPreparedMissionResponse@tGetPreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// HYPOTHESIS: the owner and the member at +0x10 are unknown; the argument is passed on as one word.
class fn_00550bdb_member
{
public:
	void fn_0053edc7(int arg);
};

class fn_00550bdb_owner
{
public:
	void fn_00550bdb(int arg);

	char	pad00[0x10];
	fn_00550bdb_member	m_10;
};

// FUNCTION: STARFLEETOP 0x00550bdb
void fn_00550bdb_owner::fn_00550bdb(int arg)
{
	m_10.fn_0053edc7(arg);
}

// FUNCTION: STARFLEETOP 0x00550bea
tGetPreparedMissionRequest::tGetPreparedMissionRequest()
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00550c25 ??_GtGetPreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vtable.
// FUNCTION: STARFLEETOP 0x00550c41 ??1tGetPreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00550c76
tGetPreparedMissionRequest::tGetPreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID id, bool flag )
	: tRequestWithResponse( replyAddress, param_2 ), fKey( id ), fFlag( flag )
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00550cfc
void tGetPreparedMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << fKey << fFlag;
}

// FUNCTION: STARFLEETOP 0x00550d34
void tGetPreparedMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 0;
	if( c != 0 )
	{
#line 126
		validate( 0 );
	}
	else
	{
		fFlag = ( input >> fKey ).Get() != 0;
	}
}
