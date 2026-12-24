// Unit:      unsorted/fn_005FC94F.cpp
// Functions: 0x005fc94f to 0x005fc94f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterBidsChanged.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nAsyncClientPlayerProcedures
{

// Unclaimed: this is 0x005fc94f, which the symbol table lists as a tMemberCallback constructor.
tCharacterBidsChanged::tCharacterBidsChanged()
{
	fn_00718f10( 6, new tMemberCallback<tCharacterBidsChanged,const nDataStore::tBuffer*>( this, fn_005fc9ff ) );
	fn_00718f10( 7, new tMemberCallback<tCharacterBidsChanged,const nDataStore::tBuffer*>( this, fn_005fcb54 ) );
	fn_00719050();
}

}
