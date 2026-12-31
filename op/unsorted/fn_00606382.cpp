#include <string>
// HYPOTHESIS: a global std::string at 0x00c3a398; its name is not known.
// FUNCTION: STARFLEETOP 0x006063c1
// FUNCTION: STARFLEETOP 0x006063b5
// FUNCTION: STARFLEETOP 0x00606382
std::string g_00c3a398 = "StarfleetCommand2";

// HYPOTHESIS: a global std::string at 0x00c3a388; its name is not known.
// FUNCTION: STARFLEETOP 0x0060640b
// FUNCTION: STARFLEETOP 0x006063d8
std::string g_00c3a388 = "8014-c119-a892-74d2";
// FUNCTION: STARFLEETOP 0x00606471
// FUNCTION: STARFLEETOP 0x0060643e
std::string g_00c3a370 = "BogusInABigWay1234567890";

#include "unsorted/nAsyncClientSecurityProcedures__tInitialize.h"
#include "Common/MemberCallback.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0060649a
nAsyncClientSecurityProcedures::tInitialize::tInitialize( void* relay )
	: field_44( relay )
{
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_006065e3 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0060668e ) );
	fn_00718f10( 2, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0060690e ) );
	fn_00719050();
	fn_006069d2();
}
