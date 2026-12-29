// Unit:      unsorted/nAsyncScoreProcedures__tRemoveBase_005A22CD.cpp
// Functions: 0x005a22cd to 0x005a25ce, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncScoreProcedures__tRemoveBase.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.h"
#include "unsorted/nStoredProcedureArguments__tRequestRemoveBase.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tAIHelmOfficer.h"	// tObject_00525081, whose name 0x00525081 has
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tSpecEntry.h"	// tSpecEntry, whose name 0x0055d2b3 has

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for message 5, the request to remove a base: keeps its position and its two numbers,
// and asks the map for the hex.
// MATCH-ONLY: the request's three getters (0x0055e60f, 0x0055d2b3, 0x00525081) and 0x00719490 are
// folded bodies; the casts reach them under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005a22cd
void nAsyncScoreProcedures::tRemoveBase::fn_005a22cd( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tRequestRemoveBase request;
	nDataStore::tInput input( pBuffer );
	input >> request;
	fn_00719050();

	tCompressedPosition location( *(const tCompressedPosition*)( (c_00427db2*)&request )->fn_0055e60f() );
	if( location.fn_0055f269() != -1 && location.fn_005e8f21() != -1 )
	{
		field_44.fn_005b6b75( location.fn_0055f269() );
		field_44.fn_005b6b81( location.fn_005e8f21() );
		field_58 = *(const int32*)&( (tSpecEntry*)&request )->fn_0055d2b3();
		field_5c = ( (tObject_00525081*)&request )->fn_00525081();

		nStoredProcedureArguments::tMetaMapHexRequest hexRequest( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ), field_44 );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xb, &hexRequest );
	}
	else
	{
		nLog::debug << "Base was to be removed, but had no location (-1,-1)" << nLog::report;
		vfunction3();
	}
}

// The callback for message 6, the map hex asked for: clears the hex's base and writes it back.
// MATCH-ONLY: the exe folds the getter of the response's hex (+0x10) with
// tMetaClientMapQueue::fn_0058c2e1 (0x0058c2e1); the cast calls it under that name.
// FUNCTION: STARFLEETOP 0x005a248e
void nAsyncScoreProcedures::tRemoveBase::fn_005a248e( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	tMetaMapHex hex( (const tMetaMapHex&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	hex.fn_0053a546( 0 );

	nStoredProcedureArguments::tMetaMapHexUpdateRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), hex );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xc, &request );
}

// The callback for message 7, the answer to the hex written back: asks the map to adjust the
// victory points for the base.
// FUNCTION: STARFLEETOP 0x005a25ce
void nAsyncScoreProcedures::tRemoveBase::fn_005a25ce( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment request( field_44, field_58, field_5c, 1 );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xe, &request );
	}
	else
	{
		nLog::error << "Tried to update a hex, but failed" << nLog::report;
		throw;
	}
}
