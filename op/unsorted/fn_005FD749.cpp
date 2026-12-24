// Unit:      unsorted/fn_005FD749.cpp
// Functions: 0x005fd749 to 0x005fd749, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterRankChanged.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nAsyncClientPlayerProcedures
{

// Unclaimed: this is 0x005fd749, which the symbol table lists as a tMemberCallback constructor.
tCharacterRankChanged::tCharacterRankChanged()
{
	fn_00718f10( 7, new tMemberCallback<tCharacterRankChanged,const nDataStore::tBuffer*>( this, fn_005fd7f9 ) );
	fn_00718f10( 8, new tMemberCallback<tCharacterRankChanged,const nDataStore::tBuffer*>( this, fn_005fd94e ) );
	fn_00719050();
}

}
