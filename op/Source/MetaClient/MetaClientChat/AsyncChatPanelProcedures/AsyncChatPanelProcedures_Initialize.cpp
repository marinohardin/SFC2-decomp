// Unit:      Source/MetaClient/MetaClientChat/AsyncChatPanelProcedures/AsyncChatPanelProcedures_Initialize.cpp
// Functions: 0x005f6fa2 to 0x005f6fa2, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0055dbb1_Owner.h"
#include "unsorted/fn_0055dbc8_Owner.h"
#include "unsorted/fn_0055dc6c_map.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/fn_005fa6cb_owner.h"
#include "unsorted/nAsyncChatPanelProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: the map as the assignment below sees it: an empty base, whose assignment leaves no
// code, then the tree, whose assignment is 0x0055dc6c. Assigned this way the map's address is
// loaded before the argument is pushed, as in the original; a direct call of 0x0055dc6c swaps them.
// HYPOTHESIS: the original's map is the library's, and has such a part.
struct fn_0055dc6c_map_empty
{
	fn_0055dc6c_map_empty& operator=( const fn_0055dc6c_map_empty& ) { return *this; }
};

struct fn_0055dc6c_map_tree
{
	fn_0055dc6c_map_tree& operator=( const fn_0055dc6c_map_tree& other )
	{
		map.fn_0055dc6c( other.map );
		return *this;
	}

	fn_0055dc6c_map map;
};

struct fn_0055dc6c_map_whole : public fn_0055dc6c_map_empty, public fn_0055dc6c_map_tree
{
};

// The callback for message 2, the chat server's description: hands it and the string after it to
// the controller, keeps the map, and asks the chat relay for the channels; the answer comes back
// as message 1.
// HYPOTHESIS: field_48 is the controller, the class 0x005f94ca is claimed on; the object
// fn_005d27f1 returns is laid out as fn_005d2a41_Object.
// MATCH-ONLY: the casts reach the response's getters (0x0058c2e1, 0x0055dbd7, 0x0055dbdb) and the
// procedure's address (0x00719490) under the names they are claimed with. The validate is written
// out: its text has the original's name of 0x005d3264. The original's assertion records it on
// line 92.
// FUNCTION: STARFLEETOP 0x005f6fa2
void nAsyncChatPanelProcedures::tInitialize::fn_005f6fa2( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tRequestChatServerInfo::tRequestChatServerInfoResponse response;
	input >> response;

	fn_00719050();

	( (fn_005fa6cb_owner*)field_48 )->fn_005f94ca( *(const nChat::tServerInfo*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	( (fn_005fa6cb_owner*)field_48 )->fn_005f9514( *( (fn_0055dbb1_Owner&)response ).fn_0055dbd7() );
	(fn_0055dc6c_map_whole&)field_4c = *(const fn_0055dc6c_map_whole*)( (fn_0055dbc8_Owner&)response ).fn_0055dbdb();

	nStoredProcedureArguments::tGetChatChannelsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ) );

	if( !( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d3264() )
	{
		nException::tValidationFailed failed( "tAddressMgr::Instance()->GetChatRelayAddress()", __FILE__, 92 );
		failed.ReportException();
	}
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d3264(), 2, &request );
}
