// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_TurnBreak.cpp
// Functions: 0x0057e639 to 0x0057e639, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncMissionProcedures__tTurnBreak.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 41 and 42.


















// FUNCTION: STARFLEETOP 0x0057e639
nAsyncMissionProcedures::tTurnBreak::tTurnBreak( void* ctlr, void* relay ) :
	field_44( relay ),
	field_48( ctlr )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 1, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_0057e7a1 ) );
	fn_00718f10( 2, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_0057e899 ) );
	fn_00719050();
}
