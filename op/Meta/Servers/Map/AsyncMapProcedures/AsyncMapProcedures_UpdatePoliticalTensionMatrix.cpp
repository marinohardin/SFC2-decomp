// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_UpdatePoliticalTensionMatrix.cpp
// Functions: 0x005b4d87 to 0x005b4d87, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncMapProcedures__tUpdatePoliticalTensionMatrix.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 35.
extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b4d7b
void fn_005b4d7b()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005b4d87
nAsyncMapProcedures::tUpdatePoliticalTensionMatrix::tUpdatePoliticalTensionMatrix( void* ctlr ) :
	field_44( tAddressMgr::Instance()->fn_005d2d7e() ),
	fpMapCtlrS( ctlr )
{
	validate( fpMapCtlrS );
	fn_00718f10( 21, new tMemberCallback<tUpdatePoliticalTensionMatrix,const nDataStore::tBuffer*>( this, fn_005b4ed4 ) );
	fn_00718f10( 22, new tMemberCallback<tUpdatePoliticalTensionMatrix,const nDataStore::tBuffer*>( this, fn_005b4f99 ) );
	fn_00719050();
}
