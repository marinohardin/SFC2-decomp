// Unit:      unsorted/fn_00560000.cpp
// Functions: 0x00560116 to 0x005602ac, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBTimeProc/AsyncDatabaseProcedure_GetCurrentTurn.h"
#include "Common/Callback.h"
#define DATASTORE_OUT_OF_LINE_INPUT_DESTRUCTOR	// MATCH-ONLY: the copy at 0x00560275 is defined below
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nAsyncDatabaseProcedure
{

// Answers a turn request with the campaign info the database's vfunction2 fills.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's campaign info (+0x10,
// 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00560116
void tGetCurrentTurn::fn_00560116( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tTurnRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response;
	fpAsyncDatabase->vfunction2( (tCampaignInfo*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}

namespace nDataStore
{

// The game's out-of-line copy of the SDK's inline constructor.
// The check names the original's file and line.
// FUNCTION: STARFLEETOP 0x00560226
inline tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
	// MATCH-ONLY: validate( fBuffer ) written out with the original's file and line. A #line with
	// this path makes the compiler stop without a message.
	if( !(fBuffer) )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\..\\Common\\DataStore\\DataStoreInput.cpp", 43 );
		failed.ReportException();
	}
}

// The game's out-of-line copy of the SDK's inline destructor.
// FUNCTION: STARFLEETOP 0x00560275
inline tInput::~tInput()
{
	Close( fCleanUpBuffer );
}

// The game's out-of-line copy of the SDK's inline Close.
// FUNCTION: STARFLEETOP 0x0056027f
inline tBuffer* tInput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = NULL;
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete const_cast<tBuffer*>( fBuffer );
		}
		else
		{
			buffer = const_cast<tBuffer*>( fBuffer );
		}
		fBuffer = NULL;
	}
	return buffer;
}

}

// MATCH-ONLY: taking its address makes VC6 emit the inline Close above.
nDataStore::tBuffer* (nDataStore::tInput::*gEmitInputClose)( bool ) = &nDataStore::tInput::Close;

// The SDK's template body, which Common/Callback.h leaves to the units that instantiate it.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

// The deleting destructor of tCallback<const nDataStore::tBuffer*>.
// ~tCallback is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x005602ac ??_G?$tCallback@PBVtBuffer@nDataStore@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCallback< const nDataStore::tBuffer* >;

// MATCH-ONLY: never called; makes VC6 emit the inline constructor above.
#pragma inline_depth( 0 )
void fn_00560226_use( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
}
#pragma inline_depth()
