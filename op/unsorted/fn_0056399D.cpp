// Unit:      unsorted/fn_0056399D.cpp
// Functions: 0x0056399d to 0x00563a18, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncDatabaseProcedure__tKillCharacters.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00563991 _$E17
fn_004bd431_Object g_00563991_object;

namespace nAsyncDatabaseProcedure
{

// FUNCTION: STARFLEETOP 0x0056399d
tKillCharacters::tKillCharacters( tAsyncDatabase* pAsyncDatabase )
	: tAsyncDatabaseProcedure( pAsyncDatabase )
{
	fn_00718f10( 0x19, new tMemberCallback<tKillCharacters,const nDataStore::tBuffer*>( this, fn_00563a6f ) );
	fn_00719050();
}

}
