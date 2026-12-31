// Unit:      Source/MetaClient/MetaClientPlayer/AsyncClientPlayerProcedures/AsyncClientPlayerProcedures_TurnBreak.cpp
// Functions: 0x005fe544 to 0x005fe544, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientPlayerProcedures__tTurnBreak.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}
#include <stdlib.h>
// Empty lines keep the validate on the original's line, 29.
void fn_004bd431();
// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x005fe538
void fn_005fe538()
{
	atexit( fn_004bd431 );
}
// FUNCTION: STARFLEETOP 0x005fe544
nAsyncClientPlayerProcedures::tTurnBreak::tTurnBreak( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 1, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005fe654 ) );
	fn_00719050();
}
