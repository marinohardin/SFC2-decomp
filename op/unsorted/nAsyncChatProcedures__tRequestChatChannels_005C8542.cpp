// Unit:      unsorted/nAsyncChatProcedures__tRequestChatChannels_005C8542.cpp
// Functions: 0x005c8542 to 0x005c8542, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0055d28d_owner.h"
#include "unsorted/fn_0055d29c_owner.h"
#include "unsorted/fn_005c94c7_owner.h"
#include "unsorted/fn_005c9767_owner.h"
#include "unsorted/nAsyncChatProcedures__tRequestChatChannels.h"
#include "unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAccessPointer_0060422e.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's copy
// (0x004296c8). MATCH-ONLY: the SDK declares no throw(); without it the pointer's destructor below
// keeps an unwind state store that the game's copy (0x0042c75e) does not have.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/tCharacterCtlrS.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the callback for the request for the chat channels: answers with the relay's
// channels and the string it keeps at +0x2c.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) and vfunction9 (tString::mStrLen,
// 0x00716950) by the one symbol each has. 0x0055d28d is claimed with an int parameter; what it
// gets here is the vector's address.
// FUNCTION: STARFLEETOP 0x005c8542
void nAsyncChatProcedures::tRequestChatChannels::fn_005c8542( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetChatChannelsRequest request;
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tGetChatChannelsRequest::tResponse response;
	( (fn_0055d28d_owner*)&response )->fn_0055d28d( (int)&*(tAccessPointer< int, int >&)( (fn_005c9767_owner*)field_44 )->fn_005c946c() );
	( (fn_0055d29c_owner*)&response )->fn_0055d29c( *(const std::string*)( (fn_005c94c7_owner*)field_44 )->fn_005c94c7() );

	field_1c->fn_00714020( request.vfunction8().Get(), ( (const tString*)&request )->mStrLen(), &response );
}
