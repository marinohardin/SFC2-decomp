// Unit:      Meta/Servers/Score/AsyncScoreProcedures/AsyncScoreProcedures_TurnBreak.cpp
// Functions: 0x005a2708 to 0x005a2708, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncScoreProcedures__tTurnBreak.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 34.







#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a26fc _$E17
fn_004bd431_Object g_005a26fc_object;

// FUNCTION: STARFLEETOP 0x005a2708
nAsyncScoreProcedures::tTurnBreak::tTurnBreak( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 1, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005a2818 ) );
	fn_00719050();
}
