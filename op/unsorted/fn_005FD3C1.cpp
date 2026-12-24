// Unit:      unsorted/fn_005FD3C1.cpp
// Functions: 0x005fd3c1 to 0x005fd3c1, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterPrestigeChanged.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nAsyncClientPlayerProcedures
{

// Unclaimed: this is 0x005fd3c1, which the symbol table lists as a tMemberCallback constructor.
tCharacterPrestigeChanged::tCharacterPrestigeChanged()
{
	fn_00718f10( 5, new tMemberCallback<tCharacterPrestigeChanged,const nDataStore::tBuffer*>( this, fn_005fd471 ) );
	fn_00718f10( 6, new tMemberCallback<tCharacterPrestigeChanged,const nDataStore::tBuffer*>( this, fn_005fd5c6 ) );
	fn_00719050();
}

}
