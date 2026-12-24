#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerListProcedures@@).
#include "unsorted/nAsyncClientPlayerListProcedures__tInitialize.h"
// The class is in the header above; empty lines keep the line numbers.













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
