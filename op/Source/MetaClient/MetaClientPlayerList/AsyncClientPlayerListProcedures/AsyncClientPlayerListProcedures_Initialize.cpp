#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerListProcedures@@).
#include "unsorted/nAsyncClientPlayerListProcedures__tInitialize.h"
// The class is in the header above; empty lines keep the line numbers.
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// Instance is claimed as the free function 0x005d27f1. MATCH-ONLY: this inline body reaches it
// by that name; the validate text needs Instance.
inline tAddressMgr* tAddressMgr::Instance() { return (tAddressMgr*)fn_005d27f1(); }



using namespace nAsyncClientPlayerListProcedures;

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 39.



// FUNCTION: STARFLEETOP 0x00601f08
nAsyncClientPlayerListProcedures::tInitialize::tInitialize( void* relay ) :
	fRelay( relay )
{

	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_00601fec ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_006020f9 ) );
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x00601fc5
// FUNCTION: STARFLEETOP 0x00601fe1
tInitialize::~tInitialize()
{
}

















// The callback for message 0: asks the character relay for the characters.
// MATCH-ONLY: the cast reaches the procedure's address (0x00719490) under the name it is
// claimed with.
// The validate is on the original's line, 80.
// FUNCTION: STARFLEETOP 0x00601fec
void nAsyncClientPlayerListProcedures::tInitialize::fn_00601fec( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kInitialize (PlayerList)" << nLog::report;

	fn_00719050();

	nStoredProcedureArguments::tGetClientCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), 1 );

	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 8, &request );
}
