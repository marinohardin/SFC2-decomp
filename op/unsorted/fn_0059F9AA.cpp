// Unit:      unsorted/fn_0059F9AA.cpp
// Functions: 0x0059f9aa to 0x0059ff99, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncScoreProcedures__tPlaceBase.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054d080_owner.h"
#include "unsorted/fn_005a2b4a_owner.h"
#include "unsorted/fn_005a325d_owner.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.h"
#include "unsorted/nStoredProcedureArguments__tRequestPlaceBase.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_0096eca8.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// HYPOTHESIS: slot 3 of a request's vftable is 0x00716800, which sets the reply address and the
// message kind. The shared header (unsorted/nSwitch__tRequestWithResponse.h) declares it as an
// ordinary member and has another function in that slot, so the virtual call goes through this view.
class fn_0059fad5_request
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
};

// HYPOTHESIS: the object at +0xd4 of the score relay (0x005a325d returns its address). 0x005a506d
// makes the news text about a hex from a name and the hex point; it returns the tIdiom 0x005a61c0
// takes.
class fn_005a506d_owner
{
public:
	tIdiom fn_005a506d( std::string name, tHexPoint location );
};

// The callback for message 4, the request to place a base: keeps its two identifiers and its last
// value, and asks for the character the first one names.
// MATCH-ONLY: the request's three getters (0x0055e60f, 0x0055e613, 0x0055e617) and 0x00719490 are
// folded bodies; the casts reach them under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x0059f9aa
void nAsyncScoreProcedures::tPlaceBase::fn_0059f9aa( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRequestPlaceBase request;
	nDataStore::tInput input( buffer );
	input >> request;
	fn_00719050();

	field_48 = *(const nDatabase::tID*)( (c_00427db2*)&request )->fn_0055e60f();
	field_58 = ( (nStoredProcedureArguments::tSellShipRequest*)&request )->fn_0055e613();
	field_68 = ( (tObject_00528ddb*)&request )->fn_0055e617();

	nStoredProcedureArguments::tGetCharactersRequest charactersRequest( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), field_48, false );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x17, &charactersRequest );
}

// The callback for message 5, the character asked for: prepares the request for the map hex the
// character is on, takes the ship field_58 names from the character and writes the character back.
// MATCH-ONLY: the exe folds the getter of the response's characters (+0x10) with
// tMetaClientMapQueue::fn_0058c2e1 (0x0058c2e1); the cast calls it under that name.
// HYPOTHESIS: fn_005430ad_owner is the placeholder class unsorted/fn_00543000.cpp gives the
// character record, and fn_0054d080_owner the one unsorted/fn_0054D000.cpp gives the hex request.
// FUNCTION: STARFLEETOP 0x0059fad5
void nAsyncScoreProcedures::tPlaceBase::fn_0059fad5( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	std::vector<tServCharacter>& characters = (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	if( characters.size() == 0 )
	{
		nLog::error << "Tried to get a character for update, but got none back" << nLog::report;
		throw;
	}
	if( characters.size() > 1 )
	{
		nLog::error << "Tried to get one character for update, but got back many" << nLog::report;
		throw;
	}
	fn_005430ad_owner* character = (fn_005430ad_owner*)&characters[0];
	if( character->GetID() != field_48 )
	{
		nLog::error << "Tried to get a particular character for update, but got back the wrong one" << nLog::report;
		throw;
	}

	tHexPoint location = character->fn_005434b1();
	if( location.fn_0055f269() == -1 || location.fn_005e8f21() == -1 )
	{
		nLog::debug << "Character was given base while they still did not have a location (-1,-1)" << nLog::report;
		vfunction3();
		return;
	}

	( (fn_0059fad5_request*)&field_70 )->vfunction3( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ) );
	( (fn_0054d080_owner*)&field_70 )->fn_0054d080( (int)&character->fn_005434b1() );
	character->fn_005437a5( field_58 );
	field_6c = character->fn_005434a3();

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ), *character );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x18, &request );
}

// The callback for message 6, the answer to the character written back: tells the players about the
// ship and the character, and asks the map for the hex.
// FUNCTION: STARFLEETOP 0x0059fd53
void nAsyncScoreProcedures::tPlaceBase::fn_0059fd53( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		tNotifierAgent notifier;
		notifier.fn_005cba6e( field_58 );
		notifier.fn_005cbbf9( field_48 );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xb, &field_70 );
	}
	else
	{
		nLog::error << "Tried to update a character, but failed" << nLog::report;
		throw;
	}
}

// The callback for message 7, the map hex asked for: stores field_68 in the hex and writes it back.
// MATCH-ONLY: the exe folds the getter of the response's hex (+0x10) with
// tMetaClientMapQueue::fn_0058c2e1 (0x0058c2e1); the cast calls it under that name.
// FUNCTION: STARFLEETOP 0x0059fe58
void nAsyncScoreProcedures::tPlaceBase::fn_0059fe58( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	tMetaMapHex hex( (const tMetaMapHex&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	hex.fn_0053a546( field_68 );

	nStoredProcedureArguments::tMetaMapHexUpdateRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ), hex );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xc, &request );
}

// The callback for message 8, the answer to the hex written back: reports the news and asks the map
// to adjust the victory points for the base.
// HYPOTHESIS: fn_005a2b4a_owner and fn_005a325d_owner are both placeholder classes of the relay.
// FUNCTION: STARFLEETOP 0x0059ff99
void nAsyncScoreProcedures::tPlaceBase::fn_0059ff99( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse response;
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		fn_005a616c_class().fn_005a61c0( ( (fn_005a506d_owner*)( (fn_005a325d_owner*)field_44 )->fn_005a325d() )->fn_005a506d( ( (fn_005a2b4a_owner*)field_44 )->fn_005a2b6d( field_6c ), field_70.m_18 ), 0, 3, 3, 0 );

		nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment request( field_70.m_18, field_68, field_6c, 0 );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xe, &request );
	}
	else
	{
		nLog::error << "Tried to update a hex, but failed" << nLog::report;
		throw;
	}
}
