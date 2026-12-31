// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_UpdateHex.cpp
// Functions: 0x005b4a0b to 0x005b4a0b, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncMapProcedures__tUpdateHex.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 36.

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b49ff
void fn_005b49ff()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005b4a0b
nAsyncMapProcedures::tUpdateHex::tUpdateHex( void* ctlr ) :
	field_44( tAddressMgr::Instance()->fn_005d2d7e() ),
	fpMapCtlrS( ctlr )
{
	validate( fpMapCtlrS );
	fn_00718f10( 12, new tMemberCallback<tUpdateHex,const nDataStore::tBuffer*>( this, fn_005b4b6a ) );
	fn_00718f10( 13, new tMemberCallback<tUpdateHex,const nDataStore::tBuffer*>( this, fn_005b4c29 ) );
	fn_00719050();
}
