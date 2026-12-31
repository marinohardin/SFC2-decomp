// Unit:      unsorted/fn_0058784E.cpp
// Functions: 0x0058784e to 0x005878e3, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tGetShips.h"
#include "Common/MemberCallback.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00587842 _$E24
fn_004bd431_Object g_00587842_object;

// FUNCTION: STARFLEETOP 0x0058784e
nAsyncShipProcedures::tGetShips::tGetShips()
{
	fn_00718f10( 3, new tMemberCallback<tGetShips,const nDataStore::tBuffer*>( this, fn_0058793a ) );
	fn_00718f10( 4, new tMemberCallback<tGetShips,const nDataStore::tBuffer*>( this, fn_00587a13 ) );
	fn_00719050();
}
