// Unit:      Meta/Servers/Time/AsyncTimeProcedures/AsyncTimeProcedures_Initialize.cpp
// Functions: 0x005c5935 to 0x005c5935, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncTimeProcedures__tInitialize.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 34.
extern "C" int atexit(void (*func)(void));
void fn_004bd431();
// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c5929
void fn_005c5929()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005c5935
nAsyncTimeProcedures::tInitialize::tInitialize( void* relay ) :
	field_44( (int32)relay ),
	field_48( tAddressMgr::Instance()->fn_005d2d7e() )
{
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005c5a63 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005c5aec ) );
	fn_00719050();
}
