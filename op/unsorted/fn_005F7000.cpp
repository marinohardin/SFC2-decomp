// Unit:      unsorted/fn_005F7000.cpp
// Functions: 0x005f7113 to 0x005f7113, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncChatPanelProcedures__tInitialize.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0052aad3_Iterator.h"
#include "unsorted/fn_005fa55e_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.h"
#include "unsorted/tMetaClientChatCtlrC.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tSpecEntry.h"
#include <stdlib.h>

void fn_004bd431();

// The callback for the message 1: hands the chat channels to the panel's controller, then each
// entry of the procedure's map.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's string (+0x20) is read by
// tSpecEntry's getter and its channels (+0x10) by tMetaClientMapQueue's.
// HYPOTHESIS: field_48 is the controller, and the map's values are flags by name.
// FUNCTION: STARFLEETOP 0x005f7113
void nAsyncChatPanelProcedures::tInitialize::fn_005f7113( const nDataStore::tBuffer* pBuffer )
{
	typedef std::map<std::string, bool> tMap;

	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetChatChannelsRequest::tResponse response;
	input >> response;
	fn_00719050();

	( (tMetaClientChatCtlrC*)field_48 )->fn_005fa5a8( ( (tSpecEntry&)response ).fn_0055d2b3() );
	( (fn_005fa55e_owner*)field_48 )->fn_005fa55e( (const std::vector< fn_0055d86e_elem >&)((tMetaClientMapQueue&)response ).fn_0058c2e1() );
	( (tMetaClientChatCtlrC*)field_48 )->fn_005f969a();
	( (tMetaClientChatCtlrC*)field_48 )->fn_005f9767();
	( (tMetaClientChatCtlrC*)field_48 )->fn_005f97b2();

	tMap::iterator it = ( (tMap&)field_4c ).begin();
	while( true )
	{
		if( it == ( (tMap&)field_4c ).end() )
			break;
		( (tMetaClientChatCtlrC*)field_48 )->fn_005fa1a4( (*it).second, (*it).first );
		( (fn_0052aad3_Iterator*)&it )->fn_0052aad3();
	}
}

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f71f7
void fn_005f71f7()
{
	atexit( fn_004bd431 );
}
