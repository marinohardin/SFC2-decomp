// Unit:      unsorted/fn_005D14E4.cpp
// Functions: 0x005d14e4 to 0x005d14e4, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncInfoProcedures__tRequestInfo.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d14d8
void fn_005d14d8()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d14e4
nAsyncInfoProcedures::tRequestInfo::tRequestInfo( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 2, new tMemberCallback<tRequestInfo,const nDataStore::tBuffer*>( this, fn_005d159c ) );
	fn_00718f10( 3, new tMemberCallback<tRequestInfo,const nDataStore::tBuffer*>( this, fn_005d162d ) );
	fn_00719050();
}
