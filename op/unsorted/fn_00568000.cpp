// Unit:      unsorted/fn_00568000.cpp
// Functions: 0x0056807b to 0x0056807b, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_KillShips.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0056806f _$E17
fn_004bd431_Object g_0056806f_object;

namespace nAsyncDatabaseProcedure
{

// FUNCTION: STARFLEETOP 0x0056807b
tKillShips::tKillShips( tAsyncDatabase* pAsyncDatabase )
	: tAsyncDatabaseProcedure( pAsyncDatabase ), m_80( 0 )
{
	fn_00718f10( 0xb, new tMemberCallback<tKillShips,const nDataStore::tBuffer*>( this, fn_005681ca ) );
	fn_00718f10( 0xc, new tMemberCallback<tKillShips,const nDataStore::tBuffer*>( this, fn_005682b2 ) );
	fn_00718f10( 0xd, new tMemberCallback<tKillShips,const nDataStore::tBuffer*>( this, fn_00568563 ) );
	fn_00719050();
}

}
