// Unit:      Source/MetaClient/MetaClientPlayerList/AsyncClientPlayerListProcedures/AsyncClientPlayerListProcedures_CharacterLoggedOn.cpp
// Functions: 0x00601a4f to 0x00601b33, 4 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tCharacterInfoProcedure.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOn.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// The class is in its header above.Instance is claimed as the free function 0x005d27f1.
// MATCH-ONLY: this inline body reaches it by that name; the validate text needs Instance.
inline tAddressMgr* tAddressMgr::Instance() { return (tAddressMgr*)fn_005d27f1(); }


// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the cast. The callback for message 3, 0x00601ca9, is claimed on the placeholder
// class tCharacterInfoProcedure. The validate is on the original's line, 40.

#include "Tiger/tvectormath.h"
extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00601a2c
void fn_00601a2c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x00601a3d
tMatrix g_00c3a058;

// FUNCTION: STARFLEETOP 0x00601a4f
nAsyncClientPlayerListProcedures::tCharacterLoggedOn::tCharacterLoggedOn( tMetaClientPlayerListPanel* relay ) :
	fRelay( relay )
{

#line 40
	validate( relay );
#line 59
	fn_00718f10( 2, new tMemberCallback<tCharacterLoggedOn,const nDataStore::tBuffer*>( this, fn_00601b33 ) );
	fn_00718f10( 3, new tMemberCallback<tCharacterLoggedOn,const nDataStore::tBuffer*>( this,
		(void (tCharacterLoggedOn::*)( const nDataStore::tBuffer* ))&tCharacterInfoProcedure::fn_00601ca9 ) );
	fn_00719050();
}

// MATCH-ONLY: the body is empty on purpose: the destructor 0x00601b28 only sets the vtable and
// calls tAsyncProcedure's destructor, which the compiler emits implicitly.
// FUNCTION: STARFLEETOP 0x00601b0c
// FUNCTION: STARFLEETOP 0x00601b28
nAsyncClientPlayerListProcedures::tCharacterLoggedOn::~tCharacterLoggedOn()
{
}





// The callback for message 2: asks the character relay for the character that logged on.
// MATCH-ONLY: the casts reach folded functions under the names they are claimed with: the event's
// identifier (0x005e8f25) and the procedure's address (0x00719490). The validate is on the
// original's line, 80.
// FUNCTION: STARFLEETOP 0x00601b33
void nAsyncClientPlayerListProcedures::tCharacterLoggedOn::fn_00601b33( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kCharacterLoggedOn" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tNotifyEvent event;
	input >> event;

	fn_00719050();

	nStoredProcedureArguments::tGetClientCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ),
		nDatabase::tID( ( (fn_005e89fd_layout&)event ).fn_005e8f25() ), 1 );




#line 80
	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
#line 101
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 8, &request );
}
