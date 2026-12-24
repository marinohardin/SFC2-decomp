// Unit:      unsorted/fn_005FD000.cpp
// Functions: 0x005fd0ab to 0x005fd0ab, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterMedalsChanged.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nAsyncClientPlayerProcedures
{

// Unclaimed: this is 0x005fd0ab, which the symbol table lists as a tMemberCallback constructor.
tCharacterMedalsChanged::tCharacterMedalsChanged()
{
	fn_00718f10( 8, new tMemberCallback<tCharacterMedalsChanged,const nDataStore::tBuffer*>( this, fn_005fd15b ) );
	fn_00718f10( 9, new tMemberCallback<tCharacterMedalsChanged,const nDataStore::tBuffer*>( this, fn_005fd2b0 ) );
	fn_00719050();
}

}
