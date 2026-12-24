#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientPlayerProcedures__tInitialize.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientPlayerProcedures;

// Empty lines keep the validate on the original's line, 37.


















// FUNCTION: STARFLEETOP 0x005fddee
nAsyncClientPlayerProcedures::tInitialize::tInitialize( fn_005fe093_class* relay ) :
	fpMyRelay( relay )
{
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005fded2 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005fdfe8 ) );
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x005fdeab
// FUNCTION: STARFLEETOP 0x005fdec7
tInitialize::~tInitialize()
{
}
