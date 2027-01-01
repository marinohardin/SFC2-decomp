// Unit:      Source/MetaClient/MetaClientPlayer/AsyncClientPlayerProcedures/AsyncClientPlayerProcedures_CharacterChange.cpp
// Functions: 0x005fcce2 to 0x005fce42, 2 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Database/DatabaseID.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterChange.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: declared only, so that it is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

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

// The callback for message 2: asks the character relay for the player's character; the answer
// comes back as message 3.
// MATCH-ONLY: the casts reach folded functions under the names they are claimed with: the
// procedure's address (0x00719490) and the access pointer's operator* (0x00604259).
// The original's assertion records the validate on line 80.
// FUNCTION: STARFLEETOP 0x005fcce2
void nAsyncClientPlayerProcedures::tCharacterChange::fn_005fcce2( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kCharacterChange (Player)" << nLog::report;

	fn_00719050();

	nStoredProcedureArguments::tGetClientCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(), false );

#line 80
	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 8, &request );
}
#line 59"AsyncClientPlayerProcedures_CharacterChange.cpp"
