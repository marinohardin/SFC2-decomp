// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_MoveAccepted.cpp
// Functions: 0x005adf3c to 0x005adf3c, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncMapProcedures__tMoveAccepted.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 34.












// FUNCTION: STARFLEETOP 0x005adf3c
nAsyncMapProcedures::tMoveAccepted::tMoveAccepted( void* ctlr ) :
	field_44( (int)ctlr )
{
	validate( ctlr );
	fn_00718f10( 7, new tMemberCallback<tMoveAccepted,const nDataStore::tBuffer*>( this, fn_005ae07c ) );
	fn_00718f10( 8, new tMemberCallback<tMoveAccepted,const nDataStore::tBuffer*>( this, fn_005ae2a5 ) );
	fn_00719050();
}
