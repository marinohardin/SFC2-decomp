// Unit:      unsorted/nAsyncChatProcedures__tRequestServerInfo_005C87DB.cpp
// Functions: 0x005c87db to 0x005c87db, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0055db31_Owner.h"
#include "unsorted/fn_0055dbb1_Owner.h"
#include "unsorted/fn_0055dbc8_Owner.h"
#include "unsorted/fn_005c94c0_owner.h"
#include "unsorted/fn_005c94e7_owner.h"
#include "unsorted/fn_005c9507_owner.h"
#include "unsorted/nAsyncChatProcedures__tRequestServerInfo.h"
#include "unsorted/nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the callback for the request for the chat server's address: answers with the
// relay's server information, its string at +0xcc and its map at +0x120.
// MATCH-ONLY: the cast names the folded vfunction9 (tString::mStrLen, 0x00716950) by its one
// symbol. 0x0055db31 and 0x0055dbc8 are claimed with int parameters; what they get here are the
// addresses of the information and the map.
// FUNCTION: STARFLEETOP 0x005c87db
void nAsyncChatProcedures::tRequestServerInfo::fn_005c87db( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tRequestChatServerInfo request;
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tRequestChatServerInfo::tRequestChatServerInfoResponse response;
	( (fn_0055db31_Owner*)&response )->fn_0055db31( (int)( (fn_005c94e7_owner*)field_44 )->fn_005c94e7() );
	( (fn_0055dbb1_Owner*)&response )->fn_0055dbb1( *(const std::string*)( (fn_005c9507_owner*)field_44 )->fn_005c9507() );
	( (fn_0055dbc8_Owner*)&response )->fn_0055dbc8( (int)( (fn_005c94c0_owner*)field_44 )->fn_005c94c0() );

	field_1c->fn_00714020( request.vfunction8().Get(), ( (const tString*)&request )->mStrLen(), &response );
}
