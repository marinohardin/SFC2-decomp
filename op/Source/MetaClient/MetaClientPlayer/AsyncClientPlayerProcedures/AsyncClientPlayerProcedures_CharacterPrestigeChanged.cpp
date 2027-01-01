// Unit:      Source/MetaClient/MetaClientPlayer/AsyncClientPlayerProcedures/AsyncClientPlayerProcedures_CharacterPrestigeChanged.cpp
// Functions: 0x005fd471 to 0x005fd471, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterPrestigeChanged.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"

// Instance is claimed as the free function 0x005d27f1.
// MATCH-ONLY: this inline body reaches it by that name; the validate text needs Instance.
inline tAddressMgr* tAddressMgr::Instance() { return (tAddressMgr*)fn_005d27f1(); }

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// PlayerRelayC.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

namespace nAsyncClientPlayerProcedures
{

// The callback for message 5: asks the character relay for the prestige of the player's character;
// the answer comes back as message 6.
// MATCH-ONLY: the casts reach folded functions under the names they are claimed with: the
// procedure's address (0x00719490) and the access pointer's operator* (0x00604259).
// The original's assertion records the validate on line 66.
// FUNCTION: STARFLEETOP 0x005fd471
void tCharacterPrestigeChanged::fn_005fd471( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kCharacterPrestigeChanged" << nLog::report;

	fn_00719050();

	nStoredProcedureArguments::tGetCharacterPrestigeRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );

#line 66
	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 0x12, &request );
}
#line 57 "AsyncClientPlayerProcedures_CharacterPrestigeChanged.cpp"

}
