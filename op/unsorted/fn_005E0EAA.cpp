// Unit:      unsorted/fn_005E0EAA.cpp
// Functions: 0x005e0eaa to 0x005e0f0d (op/UNITS.tsv); original file unknown.

#include <string>
#include "Common/MemberCallback.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tRequestLogonInformation.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: a global std::string at 0x00c38cf8; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0ee9
// FUNCTION: STARFLEETOP 0x005e0edd
// FUNCTION: STARFLEETOP 0x005e0eaa
std::string g_00c38cf8 = "MetaViewPortHandlerNameC";

// FUNCTION: STARFLEETOP 0x005e0f0d
nAsyncClientMapProcedures::tRequestLogonInformation::tRequestLogonInformation( void* relay ) :
	field_44( relay ),
	field_48( 0 ),
	field_4c( 0 ),
	field_50( 0 )
{
	fn_00718f10( 5, new tMemberCallback<tRequestLogonInformation,const nDataStore::tBuffer*>( this, fn_005e100b ) );
	fn_00718f10( 6, new tMemberCallback<tRequestLogonInformation,const nDataStore::tBuffer*>( this, fn_005e10a6 ) );
	fn_00719050();
}
