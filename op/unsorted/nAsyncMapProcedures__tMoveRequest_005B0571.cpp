// Unit:      unsorted/nAsyncMapProcedures__tMoveRequest_005B0571.cpp
// Functions: 0x005b0571 to 0x005b064c, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <time.h>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005596e9_owner.h"
#include "unsorted/nAsyncMapProcedures__tMoveRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tRelay.h"
#include "unsorted/tSpecEntry.h"

// The callback for message 6, the client's move request: keeps it and sends the request for the
// move on with the current time; 0x005b064c takes the answer.
// MATCH-ONLY: the casts reach the request's folded getters (the identifier at +0x18, the hex at
// +0x28) and the procedure's address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b0571
void nAsyncMapProcedures::tMoveRequest::fn_005b0571( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	nStoredProcedureArguments::tMetaMapMoveRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ),
		(const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877(),
		*(const tHexPoint*)( (fn_005596e9_owner&)field_48 ).fn_005596e9(), time( NULL ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x2f, &request );
}

// The callback for message 7, the answer: with the result 2 the response goes on to the relay as
// message 7; otherwise the client gets the result, with no time left.
// HYPOTHESIS: field_44 is the map relay, whose slot 9 returns its address.
// MATCH-ONLY: the casts reach the response's folded getters (the identifier at +0x10, the hex at
// +0x20, the result at +0x0c) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b064c
void nAsyncMapProcedures::tMoveRequest::fn_005b064c( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse moved;
	input >> moved;

	fn_00719050();

	if( (int32)( (nException::tBaseException&)moved ).tBaseException::GetFile() == 2 )
	{
		field_1c->fn_00714020( ( (tRelay*)field_44 )->fn_slot9().Get(), 7, &moved );
	}
	else
	{
		nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse response(
			(const nDatabase::tID&)( (tMetaClientMapQueue&)moved ).fn_0058c2e1(),
			(const tHexPoint&)( (tSpecEntry&)moved ).fn_0055d2b3(), 0, "" );
		response.fn_00716310( (int32)( (nException::tBaseException&)moved ).tBaseException::GetFile() );
		field_1c->fn_00714020( field_48.vfunction8().Get(), 4, &response );
	}
}
