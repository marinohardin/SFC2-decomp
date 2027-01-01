// Unit:      Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/AsyncClientHelpListProcedures_GetEmpireInfo.cpp

#include "Tiger/tvectormath.h"
#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "Source/MetaClient/MetaClientHelpList/AsyncClientHelpListProcedures/nAsyncClientHelpListProcedures__tGetEmpireInfo.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id (its guard, 0x00c8193c, is
// tested just before), written out: the compiler gives its own copy a stray library line, so it
// cannot be claimed by symbol. The destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00604539
void fn_00604539()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3a208; its name is not known.
// FUNCTION: STARFLEETOP 0x0060454a
tMatrix g_00c3a208;

// FUNCTION: STARFLEETOP 0x0060455c
nAsyncClientHelpListProcedures::tGetEmpireInfo::tGetEmpireInfo( void* relay ) :
	fRelay( relay ),
	field_48( -1 )
{
#line 40
	validate( relay );
#line 22
	fn_00718f10( 2, new tMemberCallback<tGetEmpireInfo, const nDataStore::tBuffer*>( this, fn_00604644 ) );
	fn_00718f10( 3, new tMemberCallback<tGetEmpireInfo, const nDataStore::tBuffer*>( this, fn_00604764 ) );
	fn_00719050();
}
