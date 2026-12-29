// Unit:      unsorted/nAsyncCharacterProcedures__tAwardMedal_0059189F.cpp
// Functions: 0x0059189f to 0x00591b65, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncCharacterProcedures__tAwardMedal.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nStoredProcedureArguments__tAwardMedal.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tNotifierAgent.h"

using nException::tBaseException;

// Defined in unsorted/fn_005C7EAC.cpp.
long __fastcall fn_005c7fb7( tCurrentTime* param_1 );

// HYPOTHESIS: the callback for the message that awards a medal: keeps the character's ID and the
// medal, then asks for the character.
// MATCH-ONLY: the linker folded several getters these functions call with others of the same code;
// the casts reach them under the names the symbol table has (0x0055e60f, 0x005c7fb7, 0x00719490,
// 0x0058c2e1, 0x006fd600).
// FUNCTION: STARFLEETOP 0x0059189f
void nAsyncCharacterProcedures::tAwardMedal::fn_0059189f( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tAwardMedal medal;
	nDataStore::tInput input( buffer );
	input >> medal;
	fn_00719050();

	field_44 = *(const nDatabase::tID*)( (c_00427db2&)medal ).fn_0055e60f();
	field_54 = fn_005c7fb7( (tCurrentTime*)&medal );

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 14 ), field_44, false );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 9, &request );
}

// HYPOTHESIS: the callback for the character: gives it the medal and writes it back.
// FUNCTION: STARFLEETOP 0x005919b0
void nAsyncCharacterProcedures::tAwardMedal::fn_005919b0( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	std::vector< tServCharacter >& characters = (std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	if( characters.size() == 0 )
	{
		nLog::info << "Tried to get a character for update, but got none back" << nLog::report;
		vfunction3();
		return;
	}
	if( characters.size() > 1 )
	{
		nLog::error << "Tried to get one character for update, but got back many" << nLog::report;
		throw;
	}

	tServCharacter* character = characters.begin();
	if( character->GetID() != field_44 )
	{
		nLog::error << "Tried to get a particular character for update, but got back the wrong one" << nLog::report;
		throw;
	}

	( (fn_005430ad_owner*)character )->fn_0054334a( field_54 );

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 15 ), *character );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 10, &request );
}

// HYPOTHESIS: the callback for the answer to the update: tells the character's client.
// FUNCTION: STARFLEETOP 0x00591b65
void nAsyncCharacterProcedures::tAwardMedal::fn_00591b65( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	if( !( (tBaseException&)response ).tBaseException::GetFile() )
	{
		tNotifierAgent notifier;
		notifier.fn_005cbec3( field_44 );
	}
	else
	{
		nLog::error << "Tried to update a character, but failed" << nLog::report;
		throw;
	}
}
