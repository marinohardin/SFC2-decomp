// Unit:      unsorted/nAsyncMapProcedures__tChangeHexAttribute_005A9C70.cpp
// Functions: 0x005a9c70 to 0x005a9fe1, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"
#include "unsorted/nAsyncMapProcedures__tChangeHexAttribute.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCurrentTime.h"	// tCurrentTime, whose name 0x0055f269 has
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has

// MATCH-ONLY: never called; VC6 emits the library string's _Tidy here, so that it is known not to
// throw when this unit's copy of num_put's do_put( bool ) (0x0041a8b2) is compiled.
void fn_005a9c70_tidy_use( std::string* text )
{
	text->~basic_string();
}

// MATCH-ONLY: 0x005a9c70 gets the map's size before the coordinate it compares with it. VC6 does so
// for the arguments of an inline function; the plain comparison gets the coordinate first.
inline bool fn_005a9c70_less( int32u value, int32u limit )
{
	return value < limit;
}

// HYPOTHESIS: the casts: the map controller's width and height are claimed on classes of their
// own, and tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x005a9c70
void nAsyncMapProcedures::tChangeHexAttribute::fn_005a9c70( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	tHexPoint position( field_48.fn_0054ed07() );
	if( position.fn_0055f269() >= 0 &&
		fn_005a9c70_less( position.fn_0055f269(), ( (fn_005b789c_owner*)field_44 )->fn_005b789c() ) &&
		position.fn_005e8f21() >= 0 &&
		fn_005a9c70_less( position.fn_005e8f21(), ( (fn_005b78b9_owner*)field_44 )->fn_005b78b9() ) )
	{
		fn_00719050();

		nStoredProcedureArguments::tMetaMapHexRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xe ), position );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xb, &request );
	}
	else
	{
		vfunction3();
		nLog::debug << "Throwing out a bad OnChangeHexAttribute request" << nLog::report;
	}
}

// The callback for message 14, the hex: applies the requested change to a copy and writes it back.
// MATCH-ONLY: the casts reach folded getters under the names the symbol table has: the response's
// hex (+0x10, 0x0058c2e1), the request's two numbers (+0xc, 0x0055f269, and +0x10, 0x005e8f21) and
// the procedure's address (0x00719490).
// FUNCTION: STARFLEETOP 0x005a9de7
void nAsyncMapProcedures::tChangeHexAttribute::fn_005a9de7( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	tMetaMapHex hex( (const tMetaMapHex&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	if( hex.fn_00539f04() != -1 && hex.fn_00539f50() != -1 )
	{
		if( ( (tCurrentTime&)field_48 ).fn_0055f269() != 3 )
		{
			nLog::error << "Attribute change: " << (int)( (tCurrentTime&)field_48 ).fn_0055f269() << " not supported" << nLog::report;
			throw;
		}
		fn_005aa099( ( (const tHexPoint&)field_48 ).fn_005e8f21(), field_48.fn_0054ecce(), hex );

		nStoredProcedureArguments::tMetaMapHexUpdateRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xf ), hex );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xc, &request );
	}
	else
	{
		nLog::error << "Invalid hex detected" << nLog::report;
		throw;
	}
}

// The callback for message 15, the answer to the write.
// MATCH-ONLY: the response's result getter is folded with nException::tBaseException::GetFile
// (0x006fd600); the cast calls it under that name.
// FUNCTION: STARFLEETOP 0x005a9fe1
void nAsyncMapProcedures::tChangeHexAttribute::fn_005a9fe1( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	if( (int32)( (nException::tBaseException&)response ).tBaseException::GetFile() == nSwitch::tResponse::kSuccess )
	{
		return;
	}
	nLog::error << "Tried to update a hex, but failed" << nLog::report;
	throw;
}
