// Unit:      unsorted/fn_00586842.cpp
// Functions: 0x00586842 to 0x00586953, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncShipProcedures__tAssignShip.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Unclaimed: the original starts at 0x00586842, but the function list cuts it in two there and at
// 0x00586851 (after the exception prolog), so neither row can be compared with the whole body.
nAsyncShipProcedures::tAssignShip::tAssignShip( void* relay ) :
	field_84( (int32)relay )
{
	fn_00718f10( 8, new tMemberCallback<tAssignShip,const nDataStore::tBuffer*>( this, fn_005869aa ) );
	fn_00718f10( 9, new tMemberCallback<tAssignShip,const nDataStore::tBuffer*>( this, fn_00586ab4 ) );
	fn_00718f10( 10, new tMemberCallback<tAssignShip,const nDataStore::tBuffer*>( this, fn_00586b66 ) );
	fn_00718f10( 11, new tMemberCallback<tAssignShip,const nDataStore::tBuffer*>( this, fn_00586d0d ) );
	fn_00718f10( 12, new tMemberCallback<tAssignShip,const nDataStore::tBuffer*>( this, fn_00586eae ) );
	fn_00719050();
}
