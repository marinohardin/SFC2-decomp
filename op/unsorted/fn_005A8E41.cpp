// Unit:      unsorted/fn_005A8E41.cpp
// Functions: 0x005a8e41 to 0x005a8f04, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tAssignCombatDamagePrestige.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a8e35 _$E17
fn_004bd431_Object g_005a8e35_object;

// FUNCTION: STARFLEETOP 0x005a8e41
nAsyncMapProcedures::tAssignCombatDamagePrestige::tAssignCombatDamagePrestige( void* ctlr ) :
	field_44( ctlr )
{
	fn_00718f10( 22, new tMemberCallback<tAssignCombatDamagePrestige,const nDataStore::tBuffer*>( this, fn_005a8f5b ) );
	fn_00718f10( 23, new tMemberCallback<tAssignCombatDamagePrestige,const nDataStore::tBuffer*>( this, fn_005a905f ) );
	fn_00718f10( 24, new tMemberCallback<tAssignCombatDamagePrestige,const nDataStore::tBuffer*>( this, fn_005a93df ) );
	fn_00719050();
}
