// Unit:      unsorted/fn_005E0403.cpp
// Functions: 0x005e0403 to 0x005e0466 (op/UNITS.tsv); original file unknown.

#include <string>
#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientMapProcedures__tPlayerChange.h"

// HYPOTHESIS: a global std::string at 0x00c38c18; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0442
// FUNCTION: STARFLEETOP 0x005e0436
// FUNCTION: STARFLEETOP 0x005e0403
std::string g_00c38c18 = "MetaViewPortHandlerNameC";

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005e0466
nAsyncClientMapProcedures::tPlayerChange::tPlayerChange( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 7, new tMemberCallback<tPlayerChange,const nDataStore::tBuffer*>( this, fn_005e04f5 ) );
	fn_00719050();
}
