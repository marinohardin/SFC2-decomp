// Unit:      Meta/Servers/Chat/AsyncChatProcedures/AsyncChatProcedures_CharacterLoggedOff.cpp
// Functions: 0x005c814d to 0x005c814d, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nAsyncChatProcedures__tCharacterLoggedOff.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: declared only, so that it is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// Instance is claimed as the free function 0x005d27f1.
// MATCH-ONLY: this inline body reaches it by that name; the validate text needs Instance.
inline tAddressMgr* tAddressMgr::Instance() { return (tAddressMgr*)fn_005d27f1(); }

// The callback for message 5, the event: asks the character relay for the character that logged
// off; the answer comes back as message 6.
// MATCH-ONLY: the casts reach folded functions under the names they are claimed with: the event's
// identifier (0x005e8f25) and the procedure's address (0x00719490).
// The original's assertion records the validate on line 64.
// FUNCTION: STARFLEETOP 0x005c814d
void nAsyncChatProcedures::tCharacterLoggedOff::fn_005c814d( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tNotifyEvent event;
	input >> event;

	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ),
		nDatabase::tID( ( (fn_005e89fd_layout&)event ).fn_005e8f25() ), true );

#line 64
	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 7, &request );
}
#line 49 "AsyncChatProcedures_CharacterLoggedOff.cpp"
