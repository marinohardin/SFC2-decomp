// Unit:      unsorted/fn_005B0B1E.cpp
// Functions: 0x005b0b1e to 0x005b0ff0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054d279_owner.h"
#include "unsorted/fn_0054e899_owner.h"
#include "unsorted/nAsyncMapProcedures__tProcessBattle.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tObject_0096eca8.h"	// tObject_00528ddb, whose name 0x0055e617 has
#include "unsorted/tSpecEntry.h"

// 0x005d987d, in unsorted/fn_005D913F.cpp.
void fn_005d987d( tMetaMapHex* param_1, int param_2, float* param_3, int* param_4 );

// The destructor (0x0045275f) and the copy constructor (0x00572ac3) are out of line.
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::vector( const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& x );

// The callback for message 23, the request to process a battle: asks the map relay for the
// political tension matrix, or logs a battle that has no location and ends the procedure.
// MATCH-ONLY: the casts reach the request's folded getters (the hex at +0x18, the flag at +0x38)
// and the procedure's address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b0b1e
void nAsyncMapProcedures::tProcessBattle::fn_005b0b1e( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_44;

	tHexPoint location = ( (const fn_0054e899_owner&)field_44 ).fn_0054e899();
	if( location.fn_0055f269() != -1 && location.fn_005e8f21() != -1 )
	{
		fn_00719050();

		nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x18 ) );
		field_1c->fn_00714020( field_1d8.Get(), 0x14, &request );
	}
	else
	{
		nLog::debug << "Battle somehow occurred at location (-1,-1)" << nLog::report;
		if( ( (const nStoredProcedureArguments::tSetPreparedMissionsIDRequest&)field_44 ).fn_00555f85() )
			nLog::debug << "(This mystery battle was pure AI)" << nLog::report;
		vfunction3();
	}
}

// The callback for message 24, the political tension matrix: keeps it and asks the map relay for
// the hex of the battle.
// MATCH-ONLY: the casts reach the response's matrix (+0x10, 0x0058c2e1), the request's hex (+0x18)
// and the procedure's address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b0c35
void nAsyncMapProcedures::tProcessBattle::fn_005b0c35( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	field_160 = (const tPoliticalTensionMatrix&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();

	fn_00719050();

	nStoredProcedureArguments::tMetaMapHexRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x19 ),
		( (const fn_0054e899_owner&)field_44 ).fn_0054e899() );
	field_1c->fn_00714020( field_1d8.Get(), 0xb, &request );
}

// The callback for message 25, the hex: keeps it, looks up the hex's value for the battle, and
// sends the political tension matrix back as an update.
// HYPOTHESIS: what the request's three numbers and the value 0x17 mean is not recovered.
// MATCH-ONLY: the casts reach the request's numbers (+0x30, 0x00559cb4; +0x34, 0x0054deec; +0x2c,
// 0x0055e617) and the procedure's address (0x00719490) by the names the symbol table has.
// 0x005d987d is claimed with a float pointer; the value it fills in is an integer here.
// FUNCTION: STARFLEETOP 0x005b0d32
void nAsyncMapProcedures::tProcessBattle::fn_005b0d32( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	field_90 = response.m_10;
	field_88 = ( (tSpecEntry&)field_44 ).fn_00559cb4();
	field_8c = ( (tSpecEntry&)field_44 ).fn_0054deec();
	field_80 = -1;
	field_84 = -1;
	if( ( (tObject_00528ddb&)field_44 ).fn_0055e617() == 4 )
		fn_005d987d( &field_90, field_8c, (float*)&field_80, &field_84 );
	else
		fn_005d987d( &field_90, field_88, (float*)&field_80, &field_84 );
	if( field_80 != 0x17 )
		fn_005b1da0();

	fn_00719050();

	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x1a ), field_160 );
	field_1c->fn_00714020( field_1d8.Get(), 0x15, &request );
}

// The callback for message 26, the answer to the update: on success gives the matrix to the map
// controller; then sends the hex back as an update.
// MATCH-ONLY: the casts reach the response's result (0x006fd600), the push_back of the request's
// vector (0x0054d279) and the procedure's address (0x00719490) by the names the symbol table has;
// 0x005b9f12 takes the matrix's address as a number.
// FUNCTION: STARFLEETOP 0x005b0eaf
void nAsyncMapProcedures::tProcessBattle::OnGetPoliticalTensionMatrixUpdated( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	if( (int32)( (nException::tBaseException&)response ).tBaseException::GetFile() == nSwitch::tResponse::kSuccess )
		( (tMapCtlrS*)field_1c0 )->fn_005b9f12( (unsigned long)&field_160 );
	else
		nLog::error << "tProcessBattle::OnGetPoliticalTensionMatrixUpdated could not update the poltical tension matrix!" << nLog::report;

	fn_005b1662();

	fn_00719050();

	nStoredProcedureArguments::tMetaMapHexUpdateRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x1b ) );
	{
		nDatabase::tDatabaseObjectUpdate update( field_90 );
		( (fn_0054d279_owner&)request.GetHexUpdateVector() ).fn_0054d279( (int)&update );
	}
	field_1c->fn_00714020( field_1d8.Get(), 0xc, &request );
}

// The callback for message 27, the answer to the hex's update: on success gives the hex to the map
// controller; then answers the request to process the battle.
// MATCH-ONLY: the cast reaches the response's result (0x006fd600) by the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005b0ff0
void nAsyncMapProcedures::tProcessBattle::OnGetHexUpdated( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse updateResponse;
	nDataStore::tInput input( buffer );
	input >> updateResponse;

	if( (int32)( (nException::tBaseException&)updateResponse ).tBaseException::GetFile() == nSwitch::tResponse::kSuccess )
	{
		( (tMapCtlrS*)field_1c0 )->fn_005b9549( field_90 );
		( (tMapCtlrS*)field_1c0 )->fn_005b9f79();
		fn_005b2066();
	}
	else
		nLog::error << "tProcessBattle::OnGetHexUpdated could not update the hex!" << nLog::report;

	nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequestResponse response;
	response.fn_00716310( nSwitch::tResponse::kSuccess );
	field_1c->fn_00714020( field_44.vfunction8().Get(), field_44.vfunction9(), &response );
}
