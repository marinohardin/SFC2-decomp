// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_MoveRequest.cpp
// Functions: 0x005b0452 to 0x005b0452, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncMapProcedures__tMoveRequest.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 32.










// FUNCTION: STARFLEETOP 0x005b0452
nAsyncMapProcedures::tMoveRequest::tMoveRequest( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 6, new tMemberCallback<tMoveRequest,const nDataStore::tBuffer*>( this, fn_005b0571 ) );
	fn_00718f10( 7, new tMemberCallback<tMoveRequest,const nDataStore::tBuffer*>( this, fn_005b064c ) );
	fn_00719050();
}
