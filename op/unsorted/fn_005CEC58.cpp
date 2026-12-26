// Unit:      unsorted/fn_005CEC58.cpp
// Functions: 0x005cec58 to 0x005cefe0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMessengerProcedures__tRelayMessage.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tRelayMessageRequest.h"

// HYPOTHESIS: the string "MessengerRelayNameC", defined in unsorted/fn_005CE66D.cpp.
extern std::string g_00c388b8;

// HYPOTHESIS: the callback for message 5, the answer with all characters: goes on with the name of
// each.
// MATCH-ONLY: the linker folded the response's getter with others of the same code; the cast
// reaches it under the name the symbol table has (0x0058c2e1).
// FUNCTION: STARFLEETOP 0x005cec58
void nAsyncMessengerProcedures::tRelayMessage::fn_005cec58( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();
	std::vector<tServCharacter>& characters = *(std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();
	if( characters.size() == 0 )
	{
		nLog::error << "Tried to get all characters dB but got none" << nLog::report;
		throw;
	}
	// HYPOTHESIS: fn_005430ad_owner is the name unsorted/fn_00543000.cpp gives the character.
	for( std::vector<tServCharacter>::iterator character = characters.begin(); character != characters.end(); ++character )
		fn_005cee85( ( (fn_005430ad_owner*)character )->fn_005433a7() );
}

// HYPOTHESIS: asks for the character with the ID; the answer comes back as message 3.
// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 with tThreadPool::GetThreadCount
// (0x00719490); the cast reaches the body under that name.
// FUNCTION: STARFLEETOP 0x005ced4e
void nAsyncMessengerProcedures::tRelayMessage::fn_005ced4e( const nDatabase::tID& id )
{
	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), id, false );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->fn_005d2d7e().Get(), 0x14, &request );
}

// HYPOTHESIS: asks for all characters; the answer comes back as message 5.
// MATCH-ONLY: the cast to tThreadPool, as in 0x005ced4e.
// FUNCTION: STARFLEETOP 0x005cedec
void nAsyncMessengerProcedures::tRelayMessage::fn_005cedec()
{
	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), true );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->fn_005d2d7e().Get(), 0x14, &request );
}

// HYPOTHESIS: sends the kept message to the messenger relay of the character with the name.
// FUNCTION: STARFLEETOP 0x005cee85
void nAsyncMessengerProcedures::tRelayMessage::fn_005cee85( const std::string& name )
{
	nSwitch::tUniqueName relayName( g_00c388b8, name );
	tSmartPtr<nSwitch::tAddress> address = nSwitch::tSwitch::fn_00713b20()->fn_00713fd0( relayName );
	nStoredProcedureArguments::tRelayMessageRequest request( field_44 );
	field_1c->fn_00714020( address.Get(), 2, &request );
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cef5a
void fn_005cef5a()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cef66
void fn_005cef66()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cef72
void fn_005cef72()
{
	atexit(fn_004bd431);
}

#include "Switch/Switch.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tRelayMessageRequest.h"

// HYPOTHESIS: the owner is unknown; only its two functions below are known.
class fn_005cefe0_owner
{
public:
	fn_005cefe0_owner& fn_005cef7e( const std::string& text, const nDatabase::tID& id, int32 value, int32 flags );
	void fn_005cefe0( const tMetaMessage& message );
};

// FUNCTION: STARFLEETOP 0x005cef7e
fn_005cefe0_owner& fn_005cefe0_owner::fn_005cef7e( const std::string& text, const nDatabase::tID& id, int32 value, int32 flags )
{
	tMetaMessage message( text, id, value, flags ? flags : 0xff0000 );
	message.fn_005cf49a();
	fn_005cefe0( message );
	return *this;
}

// HYPOTHESIS: the cast: tObject_005d27f1 is laid out as fn_005d2a41_Object.
// FUNCTION: STARFLEETOP 0x005cefe0
void fn_005cefe0_owner::fn_005cefe0( const tMetaMessage& message )
{
	nStoredProcedureArguments::tRelayMessageRequest request( message );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020(
		( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d3406().Get(), 2, &request );
}
